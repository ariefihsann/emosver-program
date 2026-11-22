#include "intelligent.hpp"

// ============================================================
//  CONSTRUCTOR
// ============================================================

RovIntelligent::RovIntelligent(int rov_id)
    : Node("rov_intelligent_" + std::to_string(rov_id)), rov_id_(rov_id)
{
    RCLCPP_INFO(get_logger(),
                "=== ROV Node %d Starting ===", rov_id_);

    initQoS();
    initSubscription();
    initRealsenseSubscription();
    initPublisher();
    initClient();
    initTimers();

    last_publish_time_ = std::chrono::steady_clock::now();

    RCLCPP_INFO(get_logger(),
                "=== ROV-%d Ready | Publish=%d ms | CmdTimeout=%.0f ms ===",
                rov_id_, ROV_PUBLISH_MS, CMD_TIMEOUT_SEC * 1000.0);
}

// ============================================================
//  DESTRUCTOR
// ============================================================

RovIntelligent::~RovIntelligent()
{
    RCLCPP_INFO(get_logger(), "=== ROV-%d Shutting Down ===", rov_id_);

    // Log statistik final
    RCLCPP_INFO(get_logger(),
                "[FINAL] CMD RX=%lu | Jitter=%lu | Timeout=%lu",
                static_cast<unsigned long>(cmd_data_.total_rx),
                static_cast<unsigned long>(cmd_data_.jitter_count),
                static_cast<unsigned long>(cmd_data_.timeout_count));
}

// ============================================================
//  INIT: QoS
// ============================================================

void RovIntelligent::initQoS()
{
    // Command dari basestation: BEST_EFFORT + VOLATILE
    // Harus sama persis dengan publisher di strategy node basestation
    qos_cmd_ = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_cmd_.best_effort();
    qos_cmd_.durability_volatile();
    // qos_cmd_.deadline(std::chrono::milliseconds(20));
    // qos_cmd_.liveliness(RMW_QOS_POLICY_LIVELINESS_AUTOMATIC);
    // qos_cmd_.liveliness_lease_duration(std::chrono::milliseconds(200));

    // Telemetri ke basestation: BEST_EFFORT + VOLATILE
    // Harus sama persis dengan subscriber di strategy node basestation
    qos_telem_ = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_telem_.best_effort();
    qos_telem_.durability_volatile();
    qos_telem_.deadline(std::chrono::milliseconds(20));
    qos_telem_.liveliness(RMW_QOS_POLICY_LIVELINESS_AUTOMATIC);
    qos_telem_.liveliness_lease_duration(std::chrono::milliseconds(200));

    RCLCPP_INFO(get_logger(), "[QoS] Initialized.");
}

// ============================================================
//  INIT: Subscription command dari basestation
// ============================================================

void RovIntelligent::initSubscription()
{
    std::string topic = "/base/cmd/rov" + std::to_string(rov_id_);

    rclcpp::SubscriptionOptions opts;

    // Deadline callback: basestation tidak kirim command tepat waktu
    opts.event_callbacks.deadline_callback =
        [this](rclcpp::QOSDeadlineRequestedInfo &info)
    {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000,
                             "[DEADLINE] Command deadline missed! total=%d — masuk SAFE mode",
                             info.total_count);
        cmd_timeout_.store(true, std::memory_order_relaxed);
    };

    // Liveliness callback: basestation mati / disconnect
    opts.event_callbacks.liveliness_callback =
        [this](rclcpp::QOSLivelinessChangedInfo &info)
    {
        if (info.alive_count == 0)
        {
            RCLCPP_ERROR(get_logger(),
                         "[LIVELINESS] Basestation tidak aktif! Masuk SAFE mode.");
            // enterSafeMode();
        }
        else
        {
            RCLCPP_INFO(get_logger(),
                        "[LIVELINESS] Basestation kembali aktif.");
            cmd_timeout_.store(false, std::memory_order_relaxed);
        }
    };

    sub_cmd_ = this->create_subscription<rov_comm::msg::BaseCommand>(
        topic, qos_cmd_,
        std::bind(&RovIntelligent::callbackCommand, this, std::placeholders::_1),
        opts);

    RCLCPP_INFO(get_logger(), "[SUB] %s", topic.c_str());
}

void RovIntelligent::initRealsenseSubscription()
{
    // QoS sensor_data: BEST_EFFORT + VOLATILE — sama dengan qos_profile_sensor_data Python
    rclcpp::QoS qos_rs = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_rs.best_effort();
    qos_rs.durability_volatile();

    sub_realsense_ = this->create_subscription<nav_msgs::msg::Odometry>(
        "/camera/pose/sample", qos_rs,
        [this](const nav_msgs::msg::Odometry::SharedPtr msg)
        {
            float roll, pitch, yaw;
            quaternionToEuler(
                msg->pose.pose.orientation.x,
                msg->pose.pose.orientation.y,
                msg->pose.pose.orientation.z,
                msg->pose.pose.orientation.w,
                roll, pitch, yaw);

            // Lock HANYA rs_mutex_ — tidak ganggu data_mutex_
            std::lock_guard<std::mutex> lock(rs_mutex_);
            rs_data_.pos_x = static_cast<float>(msg->pose.pose.position.x);
            rs_data_.pos_y = static_cast<float>(msg->pose.pose.position.y);
            rs_data_.pos_z = static_cast<float>(msg->pose.pose.position.z);
            rs_data_.roll = roll;
            rs_data_.pitch = pitch;
            rs_data_.yaw = yaw;
            rs_data_.valid = true;
            rs_data_.last_update = std::chrono::steady_clock::now();
            // std::cout << "REALSENSE: " << rs_data_.pos_x << " | " << rs_data_.pos_y << " | " << rs_data_.pos_z << std::endl;
        });

    RCLCPP_INFO(get_logger(), "[SUB] /camera/pose/sample (Realsense T265)");
}

void RovIntelligent::quaternionToEuler(
    double qx, double qy, double qz, double qw,
    float &roll, float &pitch, float &yaw)
{
    // Roll
    double t0 = 2.0 * (qw * qx + qy * qz);
    double t1 = 1.0 - 2.0 * (qx * qx + qy * qy);
    roll = static_cast<float>(std::atan2(t0, t1) * 180.0 / M_PI);

    // Pitch
    double t2 = 2.0 * (qw * qy - qz * qx);
    t2 = std::clamp(t2, -1.0, 1.0);
    pitch = static_cast<float>(std::asin(t2) * 180.0 / M_PI);

    // Yaw
    double t3 = 2.0 * (qw * qz + qx * qy);
    double t4 = 1.0 - 2.0 * (qy * qy + qz * qz);
    yaw = static_cast<float>(std::atan2(t3, t4) * 180.0 / M_PI);
}

// ============================================================
//  INIT: Publisher telemetri ke basestation
// ============================================================

void RovIntelligent::initPublisher()
{
    std::string topic = "/rov/telemetry/rov" + std::to_string(rov_id_);

    pub_telemetry_ = this->create_publisher<rov_comm::msg::RovTelemetry>(
        "telemetry", qos_telem_);

    RCLCPP_INFO(get_logger(), "[PUB] %s", topic.c_str());

    // ── Publisher RC Override — PH1 dan PH2 ──────────────
    rc_pub_ph1_ = create_publisher<mavros_msgs::msg::OverrideRCIn>(
        "/rov1/pixhawk1/rc/override", 10);
    rc_pub_ph2_ = create_publisher<mavros_msgs::msg::OverrideRCIn>(
        "/rov1/pixhawk2/rc/override", 10);
}

// void RovIntelligent::initClient()
// {
//     // ── Service clients — PH1 ────────────────────────────
//     arming_client_ph1_ = create_client<mavros_msgs::srv::CommandBool>(
//         "/mavros/cmd/arming");
//     set_mode_client_ph1_ = create_client<mavros_msgs::srv::SetMode>(
//         "/mavros/set_mode");

//     // ── Service clients — PH2 ────────────────────────────
//     arming_client_ph2_ = create_client<mavros_msgs::srv::CommandBool>(
//         "/mavros2/cmd/arming");
//     set_mode_client_ph2_ = create_client<mavros_msgs::srv::SetMode>(
//         "/mavros2/set_mode");
// }
void RovIntelligent::initClient()
{
    // ── Service clients — Pixhawk 1 ─────────────────────────────
    arming_client_ph1_ = create_client<mavros_msgs::srv::CommandBool>(
        "/rov1/pixhawk1/cmd/arming");

    set_mode_client_ph1_ = create_client<mavros_msgs::srv::SetMode>(
        "/rov1/pixhawk1/set_mode");

    // ── Service clients — Pixhawk 2 ─────────────────────────────
    arming_client_ph2_ = create_client<mavros_msgs::srv::CommandBool>(
        "/rov1/pixhawk2/cmd/arming");

    set_mode_client_ph2_ = create_client<mavros_msgs::srv::SetMode>(
        "/rov1/pixhawk2/set_mode");
}

// ============================================================
//  INIT: Timers
// ============================================================

void RovIntelligent::initTimers()
{
    // Timer utama: publish telemetri
    timer_publish_ = this->create_wall_timer(
        std::chrono::milliseconds(ROV_PUBLISH_MS),
        std::bind(&RovIntelligent::onPublishTelemetry, this));

    // Watchdog: cek timeout command dari basestation
    timer_watchdog_ = this->create_wall_timer(
        50ms,
        std::bind(&RovIntelligent::onWatchdog, this));

    // Log statistik tiap 5 detik
    timer_stats_ = this->create_wall_timer(
        5s,
        std::bind(&RovIntelligent::onStatsLog, this));

    timer_main_ = this->create_wall_timer(
        std::chrono::milliseconds(ROV_MAINLOOP),
        std::bind(&RovIntelligent::MainLoop, this));

    RCLCPP_INFO(get_logger(),
                "[TIMER] Publish=%d ms | Watchdog=50 ms | Stats=5 s",
                ROV_PUBLISH_MS);
}

// ============================================================
//  CALLBACK: Command dari basestation
// ============================================================
void RovIntelligent::callbackCommand(const rov_comm::msg::BaseCommand::SharedPtr msg)
{
    auto now = std::chrono::steady_clock::now();

    if (msg->e_stop)
    {
        e_stop_active_.store(true, std::memory_order_relaxed);
        mavros_msgs::msg::OverrideRCIn neutral;
        for (auto &ch : neutral.channels)
            ch = 1500;

        neutral.channels[CH_AUX1] = 1800; // Forward/Backward
        neutral.channels[CH_AUX2] = 1800; // Forward/Backward

        rc_pub_ph1_->publish(neutral);
        rc_pub_ph2_->publish(neutral);

        RCLCPP_ERROR_THROTTLE(get_logger(), *get_clock(), 1000,
                              "!!! E-STOP — semua thruster dihentikan !!!");
        return;
    }

    std::lock_guard<std::mutex> lock(data_mutex_);

    // --- Hitung jitter antar command ---
    if (cmd_data_.has_data)
    {
        double dt_ms = std::chrono::duration<double, std::milli>(now - cmd_data_.last_rx).count();
        cmd_data_.jitter_ms = std::abs(dt_ms - static_cast<double>(ROV_PUBLISH_MS));

        cmd_data_.jitter_window.push_back(cmd_data_.jitter_ms);
        if (cmd_data_.jitter_window.size() > STATS_WINDOW)
            cmd_data_.jitter_window.pop_front();

        if (cmd_data_.jitter_ms > CMD_JITTER_WARN_MS)
        {
            cmd_data_.jitter_count++;
            RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000,
                                 "[JITTER] CMD jitter: %.2f ms (total=%lu)",
                                 cmd_data_.jitter_ms,
                                 static_cast<unsigned long>(cmd_data_.jitter_count));
        }
    }

    cmd_data_.last_rx = now;
    cmd_data_.has_data = true;

    // Reset timeout flag
    cmd_timeout_.store(false, std::memory_order_relaxed);

    // --- Update data command ---
    cmd_data_.e_stop = msg->e_stop;
    cmd_data_.mode = msg->mode;
    cmd_data_.state = msg->state;
    cmd_data_.arming = msg->arming;

    cmd_data_.cmd_forward = msg->cmd_forward;
    cmd_data_.cmd_lateral = msg->cmd_lateral;
    cmd_data_.cmd_throttle = msg->cmd_throttle;
    cmd_data_.cmd_yaw = msg->cmd_yaw;
    cmd_data_.cmd_pitch = msg->cmd_pitch;
    cmd_data_.cmd_roll = msg->cmd_roll;
    for (int i = 0; i < 6; ++i)
        cmd_data_.thruster[i] = msg->thruster[i];

    cmd_data_.mission_state = msg->mission_state;
    cmd_data_.target_pixhawk = msg->target_pixhawk;
    cmd_data_.controller_handler = msg->controller_handler;

    cmd_data_.gripper[0] = msg->gripper[0];
    cmd_data_.gripper[1] = msg->gripper[1];
    // std::cout << "GRIPPER: " << cmd_data_.gripper[0] << " | " << cmd_data_.gripper[1] << std::endl;

    // std::cout << "TARGET PIX: " << cmd_data_.target_pixhawk << std::endl;
    // std::cout << "ARMING: " << cmd_data_.arming << std::endl;
    // std::cout << "FORWARD: " << cmd_data_.cmd_forward << std::endl;
    // std::cout << "KONTROLL: " << cmd_data_.controller_handler << std::endl;

    // Joysticks
    cmd_data_.joy_left_x = msg->left_x;
    cmd_data_.joy_left_y = msg->left_y;
    cmd_data_.joy_right_x = msg->right_x;
    cmd_data_.joy_right_y = msg->right_y;
    cmd_data_.joy_l2 = msg->l2;
    cmd_data_.joy_r2 = msg->r2;
    cmd_data_.joy_dpad_x = msg->dpad_x;
    cmd_data_.joy_dpad_y = msg->dpad_y;

    // Buttons
    cmd_data_.joy_cross = msg->cross;
    cmd_data_.joy_circle = msg->circle;
    cmd_data_.joy_triangle = msg->triangle;
    cmd_data_.joy_square = msg->square;
    cmd_data_.joy_l1 = msg->l1;
    cmd_data_.joy_r1 = msg->r1;
    cmd_data_.joy_l2_btn = msg->l2_btn;
    cmd_data_.joy_r2_btn = msg->r2_btn;
    cmd_data_.joy_select = msg->select;
    cmd_data_.joy_start = msg->start;
    cmd_data_.joy_l3 = msg->l3;
    cmd_data_.joy_r3 = msg->r3;
    cmd_data_.joy_home = msg->home;

    if (cmd_data_.joy_l1)
        RCLCPP_INFO(get_logger(), "RELEASE MINI ROV");

    if (cmd_data_.joy_r1)
        RCLCPP_INFO(get_logger(), "GRIP MINI ROV");

    if (cmd_data_.joy_l3)
        RCLCPP_INFO(get_logger(), "SWITCH TO MAIN ROV");

    if (cmd_data_.joy_r3)
        RCLCPP_INFO(get_logger(), "SWITCH TO MINI ROV");
}

// ============================================================
//  LOGIC: Terapkan command ke aktuator ROV
// ============================================================
void RovIntelligent::MainLoop()
{
    // Make sure access to mission_state is thread-safe
    // uint8_t current_mission_state;
    // {
    //     std::lock_guard<std::mutex> lock(data_mutex_);
    //     current_mission_state = cmd_data_.mission_state;
    // }

    // if (current_mission_state == MANUAL_OP)
    // {
    //     // printf("MASUK MANUAL\n");
    applyCommand();
    // }
    // else if (current_mission_state == AUTONOMUS_OP)
    // {
    //     // printf("MASUK AUTO\n");
    //     fullAutonomus();
    // }
}

void RovIntelligent::applyCommand()
{
    // std::cout << "MAINLOOP APPLY COMMAND" << std::endl;
    if (e_stop_active_.load(std::memory_order_relaxed) ||
        cmd_timeout_.load(std::memory_order_relaxed))
    {
        mavros_msgs::msg::OverrideRCIn neutral;
        for (auto &ch : neutral.channels)
            ch = 1500;

        neutral.channels[CH_AUX1] = 1800; // Forward/Backward
        neutral.channels[CH_AUX2] = 1800; // Forward/Backward

        rc_pub_ph1_->publish(neutral);
        rc_pub_ph2_->publish(neutral);
        return;
    }

    CommandData local_cmd;
    {
        std::lock_guard<std::mutex> lock(data_mutex_);
        if (!cmd_data_.has_data)
            return;
        local_cmd = cmd_data_;
    }

    if (local_cmd.e_stop)
    {
        mavros_msgs::msg::OverrideRCIn neutral;
        for (auto &ch : neutral.channels)
            ch = 1500;

        neutral.channels[CH_AUX1] = 1800; // Forward/Backward
        neutral.channels[CH_AUX2] = 1800; // Forward/Backward

        rc_pub_ph1_->publish(neutral);
        rc_pub_ph2_->publish(neutral);
        return;
    }

    // printf("FORWARDDDDD %f\n", local_cmd.cmd_forward);

    // Use unified publish logic
    publishControl(local_cmd);
}

void RovIntelligent::fullAutonomus()
{
    // // 1. Safety Guard Checks
    // if (e_stop_active_.load(std::memory_order_relaxed) ||
    //     cmd_timeout_.load(std::memory_order_relaxed))
    // {
    //     mavros_msgs::msg::OverrideRCIn neutral;
    //     for (auto &ch : neutral.channels)
    //         ch = 1500;
    //     rc_pub_ph1_->publish(neutral);
    //     rc_pub_ph2_->publish(neutral);

    //     // Reset state machine to safety baseline
    //     return;
    // }

    // // 2. Create local command copy for autonomous override
    CommandData auto_cmd;
    {
        std::lock_guard<std::mutex> lock(data_mutex_);
        auto_cmd = cmd_data_; // Initialize baseline from telemetry/sensors
    }

    // auto_cmd.target_pixhawk = BC_ALL;
    // auto_cmd.arming = 1;

    // static int state_auto = 1;
    // switch (state_auto)
    // {
    // case 0:
    //     printf("CASEEEEE0\n");

    //     if (counterTime(5000))
    //     {
    //         state_auto = 1;
    //         resetTime();
    //     }
    //     break;
    // case 1:
    //     printf("CASEEEEE1\n");

    //     auto_cmd.cmd_forward = 1700;
    //     if (counterTime(5000))
    //     {
    //         state_auto = 2;
    //         resetTime();
    //     }
    //     break;
    // case 2:
    //     printf("CASEEEEE2\n");

    //     auto_cmd.cmd_forward = 1200;
    //     if (counterTime(5000))
    //     {

    //         state_auto = 1;
    //         resetTime();
    //     }
    //     break;
    // default:
    //     break;
    // }

    //

    //

    publishControl(auto_cmd);
}
// ============================================================
//  TIMER: Publish Telemetri ke Basestation
// ============================================================

void RovIntelligent::onPublishTelemetry()
{
    auto now = std::chrono::steady_clock::now();

    // --- Deteksi jitter timer publish itu sendiri ---
    if (!first_publish_)
    {
        double dt_ms = std::chrono::duration<double, std::milli>(
                           now - last_publish_time_)
                           .count();

        if (dt_ms > static_cast<double>(ROV_PUBLISH_MS) * 2.0)
        {
            RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 500,
                                 "[TIMER_JITTER] Publish terlambat: %.2f ms", dt_ms);
        }
    }
    else
    {
        first_publish_ = false;
    }

    last_publish_time_ = now;

    // --- Bangun pesan telemetri ---
    rov_comm::msg::RovTelemetry telem;
    fillTelemetryMsg(telem);

    pub_telemetry_->publish(telem);
}

// ============================================================
//  TIMER: Watchdog — deteksi timeout command
// ============================================================

// void RovIntelligent::onWatchdog()
// {
//     std::lock_guard<std::mutex> lock(data_mutex_);

//     if (!cmd_data_.has_data)
//         return;

//     double dt_sec = std::chrono::duration<double>(
//                         std::chrono::steady_clock::now() - cmd_data_.last_rx)
//                         .count();

//     if (dt_sec > CMD_TIMEOUT_SEC)
//     {
//         if (!cmd_timeout_.load(std::memory_order_relaxed))
//         {
//             cmd_data_.timeout_count++;
//             cmd_timeout_.store(true, std::memory_order_relaxed);

//             RCLCPP_ERROR(get_logger(),
//                          "[WATCHDOG] Command TIMEOUT! %.0f ms tanpa data (total=%lu) — SAFE MODE",
//                          dt_sec * 1000.0,
//                          static_cast<unsigned long>(cmd_data_.timeout_count));

//             // enterSafeMode();
//         }
//     }
// }

void RovIntelligent::onWatchdog()
{
    std::lock_guard<std::mutex> lock(data_mutex_);

    if (!cmd_data_.has_data)
        return;

    double dt_sec = std::chrono::duration<double>(
                        std::chrono::steady_clock::now() - cmd_data_.last_rx)
                        .count();

    if (dt_sec > CMD_TIMEOUT_SEC)
    {
        if (!cmd_timeout_.load(std::memory_order_relaxed))
        {
            cmd_data_.timeout_count++;
            cmd_timeout_.store(true, std::memory_order_relaxed);

            RCLCPP_ERROR(get_logger(),
                         "[WATCHDOG] Timeout %.0f ms — SAFE MODE | behavior=%s",
                         dt_sec * 1000.0,
                         TIMEOUT_BEHAVIOR == TimeoutBehavior::HOLD ? "HOLD" : TIMEOUT_BEHAVIOR == TimeoutBehavior::DISARMING ? "DISARM"
                                                                                                                             : "NEUTRAL");

            enterSafeMode();
            applyTimeoutBehavior(); // ← handle sekali saat masuk timeout
        }
        else
        {
            // Sudah timeout — kirim terus sesuai behavior (heartbeat)
            applyTimeoutBehavior();
        }
    }
    else if (cmd_timeout_.load(std::memory_order_relaxed))
    {
        // Recovery dari timeout
        cmd_timeout_.store(false, std::memory_order_relaxed);
        RCLCPP_WARN(get_logger(), "[WATCHDOG] Recovery dari timeout");

        // Invalidate ph_state_ supaya arming & mode di-reapply
        // saat command pertama masuk setelah recovery
        ph_state_[1] = {-1, -1};
        ph_state_[2] = {-1, -1};
        last_target_pixhawk_ = -1;
    }
}

void RovIntelligent::applyTimeoutBehavior()
{
    switch (TIMEOUT_BEHAVIOR)
    {
    case TimeoutBehavior::HOLD:
    {
        if (!has_valid_rc_)
        {
            // Belum pernah dapat RC valid — fallback neutral
            mavros_msgs::msg::OverrideRCIn neutral;
            for (auto &ch : neutral.channels)
                ch = 1500;

            neutral.channels[CH_AUX1] = 1800; // Forward/Backward
            neutral.channels[CH_AUX2] = 1800; // Forward/Backward

            rc_pub_ph1_->publish(neutral);
            rc_pub_ph2_->publish(neutral);
        }
        else
        {
            // Tahan posisi terakhir — kirim 65535 (no-change heartbeat)
            mavros_msgs::msg::OverrideRCIn rc_nochange;
            for (auto &ch : rc_nochange.channels)
                ch = 65535;

            rc_nochange.channels[CH_AUX1] = 1800; // Forward/Backward
            rc_nochange.channels[CH_AUX2] = 1800; // Forward/Backward

            rc_pub_ph1_->publish(rc_nochange);
            rc_pub_ph2_->publish(rc_nochange);

            RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 1000,
                                 "[TIMEOUT] Holding last RC state");
        }
        break;
    }

    case TimeoutBehavior::NEUTRAL:
    {
        mavros_msgs::msg::OverrideRCIn neutral;
        for (auto &ch : neutral.channels)
            ch = 1500;

        neutral.channels[CH_AUX1] = 1800; // Forward/Backward
        neutral.channels[CH_AUX2] = 1800; // Forward/Backward

        rc_pub_ph1_->publish(neutral);
        rc_pub_ph2_->publish(neutral);
        break;
    }

    case TimeoutBehavior::DISARMING:
    {
        mavros_msgs::msg::OverrideRCIn neutral;
        for (auto &ch : neutral.channels)
            ch = 1500;

        neutral.channels[CH_AUX1] = 1800; // Forward/Backward
        neutral.channels[CH_AUX2] = 1800; // Forward/Backward

        rc_pub_ph1_->publish(neutral);
        rc_pub_ph2_->publish(neutral);

        // Disarm kedua pixhawk
        call_arming_service(false, BC_ALL);
        ph_state_[1].arming = 0;
        ph_state_[2].arming = 0;

        RCLCPP_ERROR_THROTTLE(get_logger(), *get_clock(), 2000,
                              "[TIMEOUT] DISARM — koneksi hilang");
        break;
    }
    }
}

// ============================================================
//  TIMER: Log Statistik
// ============================================================

void RovIntelligent::onStatsLog()
{
    auto mode = current_mission_.load(std::memory_order_relaxed);

    // Baca data tanpa lock (hanya logging, toleran sedikit stale)
    // RCLCPP_INFO(get_logger(),
    //             "──────────── ROV-%d Status ────────────", rov_id_);
    // RCLCPP_INFO(get_logger(),
    //             "  Mode   : %s | E-Stop: %s | Timeout: %s",
    //             modeToStr(mode),
    //             e_stop_active_.load() ? "ACTIVE" : "off",
    //             cmd_timeout_.load() ? "YES" : "no");
    // RCLCPP_INFO(get_logger(),
    //             "  CMD    : RX=%lu | Jitter=%lu | Timeout=%lu | last_jitter=%.2f ms",
    //             static_cast<unsigned long>(cmd_data_.total_rx),
    //             static_cast<unsigned long>(cmd_data_.jitter_count),
    //             static_cast<unsigned long>(cmd_data_.timeout_count),
    //             cmd_data_.jitter_ms);
    // RCLCPP_INFO(get_logger(),
    //             "  Sensor : embedded=%s | vision=%s",
    //             sensor_data_.valid ? "OK" : "NO DATA",
    //             vision_data_.valid ? "OK" : "NO DATA");
    // RCLCPP_INFO(get_logger(),
    //             "  Pos    : x=%.2f y=%.2f depth=%.2f heading=%.1f°",
    //             sensor_data_.pos_x, sensor_data_.pos_y,
    //             sensor_data_.depth, sensor_data_.heading);
    // RCLCPP_INFO(get_logger(),
    //             "  Battery: %.1f V (%.1f%%)",
    //             sensor_data_.battery_v, sensor_data_.battery_pct);
    // RCLCPP_INFO(get_logger(),
    //             "───────────────────────────────────────");
}

// ============================================================
//  LOGIC: Masuk Safe Mode
//  Dipanggil saat timeout atau liveliness loss
// ============================================================

void RovIntelligent::enterSafeMode()
{
    current_mission_.store(RovMode::SAFE, std::memory_order_relaxed);
}

// ============================================================
//  HELPER: Isi pesan telemetri dari data lokal
// ============================================================

void RovIntelligent::fillTelemetryMsg(rov_comm::msg::RovTelemetry &msg)
{
    // Baca realsense dulu dengan rs_mutex_ — SEBELUM lock data_mutex_
    // (urutan lock harus konsisten untuk hindari deadlock)
    RealsenseData rs_snap;
    {
        std::lock_guard<std::mutex> rs_lock(rs_mutex_);
        rs_snap = rs_data_;
    }

    std::lock_guard<std::mutex> lock(data_mutex_);

    msg.header.stamp = this->now();
    msg.header.frame_id = "rov_" + std::to_string(rov_id_);

    // Field sensor existing — tidak diubah
    msg.pos_x = sensor_data_.pos_x;
    msg.pos_y = sensor_data_.pos_y;
    msg.pos_z = sensor_data_.pos_z;
    msg.heading = sensor_data_.heading;
    msg.depth = sensor_data_.depth;
    msg.roll = sensor_data_.roll;
    msg.pitch = sensor_data_.pitch;
    msg.battery_v = sensor_data_.battery_v;
    msg.battery_pct = sensor_data_.battery_pct;
    msg.arm_status = sensor_data_.arm_status;
    msg.mission_state = static_cast<int>(
        current_mission_.load(std::memory_order_relaxed));

    msg.rs_pos_x = rs_snap.pos_x;
    msg.rs_pos_y = rs_snap.pos_y;
    msg.rs_pos_z = rs_snap.pos_z;
    msg.rs_roll = rs_snap.roll;
    msg.rs_pitch = rs_snap.pitch;
    msg.rs_yaw = rs_snap.yaw;
    msg.rs_valid = rs_snap.valid;
    // ────────────────────────────────────────────────────
}

// ============================================================
//  PUBLIC: Update data dari BrokerNode (thread-safe)
// ============================================================

void RovIntelligent::updateEmbeddedData(const EmbeddedSensorData &data)
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    sensor_data_ = data;
}

void RovIntelligent::updateVisionData(const VisionData &data)
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    vision_data_ = data;
}

// ============================================================
//  HELPER: Mode ke string
// ============================================================

const char *RovIntelligent::modeToStr(RovMode m) const
{
    switch (m)
    {
    case RovMode::IDLE:
        return "IDLE";
    case RovMode::MANUAL:
        return "MANUAL";
    case RovMode::AUTO:
        return "AUTO";
    case RovMode::RETURN:
        return "RETURN";
    case RovMode::ESTOP:
        return "E-STOP";
    case RovMode::SAFE:
        return "SAFE";
    case RovMode::STABILIZE:
        return "STABILIZE";
    case RovMode::DEPTH_HOLD:
        return "DEPTH_HOLD";
    default:
        return "???";
    }
}

// PIXHAWK

void RovIntelligent::call_arming_service(bool arm, int target)
{
    // std::cout << "ARMING SERVICE" << std::endl;
    // Pilih client berdasarkan target
    auto client_ph1 = arming_client_ph1_;
    auto client_ph2 = arming_client_ph2_;

    auto do_arm = [this, arm](
                      rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr client,
                      const std::string &label)
    {
        if (!client->service_is_ready())
        {
            RCLCPP_WARN(get_logger(), "[%s] Arming service not ready", label.c_str());
            return;
        }
        auto req = std::make_shared<mavros_msgs::srv::CommandBool::Request>();
        req->value = arm;
        client->async_send_request(req,
                                   [this, arm, label](
                                       rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedFuture f)
                                   {
                                       RCLCPP_INFO(get_logger(), "[%s] %s: %s",
                                                   label.c_str(),
                                                   arm ? "ARM" : "DISARM",
                                                   f.get()->success ? "OK" : "FAILED");
                                   });
    };

    switch (target)
    {
    case 0:
        do_arm(client_ph1, "PH1");
        do_arm(client_ph2, "PH2");
        break;
    case 1:
        do_arm(client_ph1, "PH1");
        break;
    case 2:
        do_arm(client_ph2, "PH2");
        break;
    }
}

void RovIntelligent::call_set_mode_service(const std::string &mode, int target)
{
    auto do_set_mode = [this, &mode](
                           rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr client,
                           const std::string &label)
    {
        if (!client->service_is_ready())
        {
            RCLCPP_WARN(get_logger(), "[%s] SetMode service not ready", label.c_str());
            return;
        }
        auto req = std::make_shared<mavros_msgs::srv::SetMode::Request>();
        req->custom_mode = mode;
        client->async_send_request(req,
                                   [this, mode, label](
                                       rclcpp::Client<mavros_msgs::srv::SetMode>::SharedFuture f)
                                   {
                                       RCLCPP_INFO(get_logger(), "[%s] SetMode %s: %s",
                                                   label.c_str(), mode.c_str(),
                                                   f.get()->mode_sent ? "SENT" : "FAILED");
                                   });
    };

    switch (target)
    {
    case 0:
        do_set_mode(set_mode_client_ph1_, "PH1");
        do_set_mode(set_mode_client_ph2_, "PH2");
        break;
    case 1:
        do_set_mode(set_mode_client_ph1_, "PH1");
        break;
    case 2:
        do_set_mode(set_mode_client_ph2_, "PH2");
        break;
    }
}

// void RovIntelligent::publish_rc_override(float vel)
// {
//     auto out = mavros_msgs::msg::OverrideRCIn();

//     // 65535 (UINT16_MAX) is the MAVLink sentinel meaning "no change" for a channel.
//     for (auto &ch : out.channels)
//     {
//         ch = 65535;
//     }

//     // // Forward/back -> Channel 5
//     // out.channels[CH_FORWARD] = static_cast<uint16_t>(
//     //     PWM_NEUTRAL + (-msg->axes[AXIS_LEFT_X]) * PWM_RANGE);

//     // // Lateral (left/right) -> Channel 6
//     // out.channels[CH_LATERAL] = static_cast<uint16_t>(
//     //     PWM_NEUTRAL + msg->axes[AXIS_LEFT_Y] * PWM_RANGE);

//     // // Yaw -> Channel 4
//     // out.channels[CH_YAW] = static_cast<uint16_t>(
//     //     PWM_NEUTRAL + (-msg->axes[AXIS_RIGHT_X]) * PWM_RANGE);

//     // // Vertical/throttle -> Channel 3
//     // float l2_pressed = (1.0f - msg->axes[AXIS_L2]) / 2.0f;
//     // float r2_pressed = (1.0f - msg->axes[AXIS_R2]) / 2.0f;
//     // float z_normalized = r2_pressed - l2_pressed; // -1.0 to 1.0
//     // out.channels[CH_THROTTLE] = static_cast<uint16_t>(
//     //     PWM_NEUTRAL + z_normalized * PWM_RANGE);

//     // rc_override_pub->publish(out);
// }

mavros_msgs::msg::OverrideRCIn RovIntelligent::buildRCOverride(
    const CommandData &msg)
{
    mavros_msgs::msg::OverrideRCIn rc;

    // 65535 (UINT16_MAX) is the MAVLink sentinel meaning "no change" for a channel.
    for (auto &ch : rc.channels)
    {
        ch = 65535;
    }

    // switch (msg.controller_handler)
    // {
    // case HANDLER_JOY:
    // { // Forward/back . Channel 5
    //     rc.channels[CH_FORWARD] = static_cast<uint16_t>(
    //         PWM_NEUTRAL + (-msg.joy_left_x) * PWM_RANGE);

    //     // Lateral (left/right) . Channel 6
    //     rc.channels[CH_LATERAL] = static_cast<uint16_t>(
    //         PWM_NEUTRAL + (msg.joy_left_y) * PWM_RANGE);

    //     // Yaw . Channel 4
    //     rc.channels[CH_YAW] = static_cast<uint16_t>(
    //         PWM_NEUTRAL + (-msg.joy_right_x) * PWM_RANGE);

    //     // Pitch . Diterapkan ke semua channel AUX dan MAIN 7-8
    //     uint16_t pitch_pwm = static_cast<uint16_t>(
    //         PWM_NEUTRAL + (-msg.joy_right_y) * PWM_RANGE);

    //     rc.channels[CH_AUX1] = pitch_pwm;
    //     rc.channels[CH_AUX2] = pitch_pwm;
    //     rc.channels[CH_AUX3] = pitch_pwm;
    //     rc.channels[CH_AUX4] = pitch_pwm;
    //     rc.channels[CH_AUX5] = pitch_pwm;
    //     rc.channels[CH_AUX6] = pitch_pwm;
    //     rc.channels[CH_MAIN_7] = pitch_pwm;
    //     rc.channels[CH_MAIN_8] = pitch_pwm;

    //     // Vertical/throttle . Channel 3 (Kalkulasi dari L2 dan R2)
    //     float l2_pressed = (1.0f - msg.joy_l2) / 2.0f;
    //     float r2_pressed = (1.0f - msg.joy_r2) / 2.0f;
    //     float z_normalized = r2_pressed - l2_pressed; // Range: -1.0 to 1.0

    //     rc.channels[CH_THROTTLE] = static_cast<uint16_t>(
    //         PWM_NEUTRAL + z_normalized * PWM_RANGE);
    //     break;
    // }
    // case HANDLER_GCS:
    rc.channels[CH_FORWARD] = static_cast<uint16_t>(msg.cmd_forward);
    rc.channels[CH_LATERAL] = static_cast<uint16_t>(msg.cmd_lateral);
    rc.channels[CH_THROTTLE] = static_cast<uint16_t>(msg.cmd_throttle);
    rc.channels[CH_ROLL] = static_cast<uint16_t>(msg.cmd_roll);
    rc.channels[CH_PITCH] = static_cast<uint16_t>(msg.cmd_pitch);
    rc.channels[CH_YAW] = static_cast<uint16_t>(msg.cmd_yaw);

    rc.channels[CH_AUX1] = static_cast<uint16_t>(msg.gripper[0]);
    rc.channels[CH_AUX2] = static_cast<uint16_t>(msg.gripper[1]);
    //     break;
    // default:
    // break;
    // }

    return rc;
}

// mavros_msgs::msg::OverrideRCIn RovIntelligent::buildRCOverride(
//     const rov_comm::msg::BaseCommand::SharedPtr msg)
// {
//     mavros_msgs::msg::OverrideRCIn rc;

//     // Semua channel default ke NO_CHANGE
//     for (auto &ch : rc.channels)
//         ch = 65535;

//     // Map command ke channel PWM
//     // Sesuaikan nomor channel dengan konfigurasi Pixhawk Gun
//     rc.channels[CH_FORWARD] = static_cast<uint16_t>(msg->cmd_forward);
//     rc.channels[CH_LATERAL] = static_cast<uint16_t>(msg->cmd_lateral);
//     rc.channels[CH_THROTTLE] = static_cast<uint16_t>(msg->cmd_throttle);
//     rc.channels[CH_YAW] = static_cast<uint16_t>(msg->cmd_yaw);

//     return rc;
// }

mavros_msgs::msg::OverrideRCIn RovIntelligent::ph1_neutral_msg()
{
    mavros_msgs::msg::OverrideRCIn rc;
    for (auto &ch : rc.channels)
        ch = 1500; // semua netral
    return rc;
}

mavros_msgs::msg::OverrideRCIn RovIntelligent::ph2_neutral_msg()
{
    mavros_msgs::msg::OverrideRCIn rc;
    for (auto &ch : rc.channels)
        ch = 1500; // semua netral
    return rc;
}

// void RovIntelligent::publishControl(const CommandData &cmd)
// {
//     // 1. Arming State Management
//     if (cmd.arming != last_arming_)
//     {
//         // std::cout << "UBAH ARMING" << std::endl;
//         last_arming_ = cmd.arming;
//         call_arming_service(cmd.arming == 1, cmd.target_pixhawk);
//     }

//     // 2. Mode State Management
//     if (cmd.mode != last_mode_)
//     {
//         last_mode_ = cmd.mode;
//         std::string mode_str = "MANUAL";
//         switch (cmd.mode)
//         {
//         case 1:
//             mode_str = "STABILIZE";
//             break;
//         case 2:
//             mode_str = "ALT_HOLD";
//             break;
//         case 3:
//             mode_str = "AUTO";
//             break;
//         default:
//             mode_str = "MANUAL";
//             break;
//         }
//         call_set_mode_service(mode_str, cmd.target_pixhawk);
//     }

//     // 3. Generate RC Override & Route to Pixhawk(s)
//     auto rc_msg = buildRCOverride(cmd);

//     switch (cmd.target_pixhawk)
//     {
//     case BC_ALL:
//         // printf("PUBLISHHHHHH SEMWAAAA\n");
//         rc_pub_ph1_->publish(rc_msg);
//         rc_pub_ph2_->publish(rc_msg);
//         break;
//     case BC_PIX1:
//         rc_pub_ph1_->publish(rc_msg);
//         break;
//     case BC_PIX2:
//         rc_pub_ph2_->publish(rc_msg);
//         break;
//     }

//     // printf("PUBLISHHHHHH\n");
// }
// Di intelligent.cpp — publishControl() full replace
void RovIntelligent::publishControl(const CommandData &cmd)
{
    auto now = std::chrono::steady_clock::now();

    // ── Helper: cooldown guard ────────────────────────────────
    auto cooldown_ok = [&](std::chrono::steady_clock::time_point &last_call) -> bool
    {
        double elapsed = std::chrono::duration<double, std::milli>(now - last_call).count();
        return elapsed >= SERVICE_COOLDOWN_MS;
    };

    // ── Helper: arming per pixhawk ────────────────────────────
    auto apply_arming = [&](int ph_idx)
    {
        if (cmd.arming != ph_state_[ph_idx].arming && cooldown_ok(ph_state_[ph_idx].last_arming_call))
        {
            ph_state_[ph_idx].arming = cmd.arming;
            ph_state_[ph_idx].last_arming_call = now;
            call_arming_service(cmd.arming == 1, ph_idx);
            RCLCPP_INFO(get_logger(), "[CTRL] PH%d arming → %d", ph_idx, cmd.arming);
        }
    };

    // ── Helper: mode per pixhawk ──────────────────────────────
    auto apply_mode = [&](int ph_idx)
    {
        if (cmd.mode != ph_state_[ph_idx].mode && cooldown_ok(ph_state_[ph_idx].last_mode_call))
        {
            ph_state_[ph_idx].mode = cmd.mode;
            ph_state_[ph_idx].last_mode_call = now;

            std::string mode_str;
            switch (cmd.mode)
            {
            case 1:
                mode_str = "STABILIZE";
                break;
            case 2:
                mode_str = "ALT_HOLD";
                break;
            case 3:
                mode_str = "AUTO";
                break;
            default:
                mode_str = "MANUAL";
                break;
            }
            call_set_mode_service(mode_str, ph_idx);
            RCLCPP_INFO(get_logger(), "[CTRL] PH%d mode → %s", ph_idx, mode_str.c_str());
        }
    };

    // ── Deteksi switch target ─────────────────────────────────
    if (cmd.target_pixhawk != last_target_pixhawk_)
    {
        RCLCPP_INFO(get_logger(), "[CTRL] Target switch %d → %d",
                    last_target_pixhawk_, cmd.target_pixhawk);

        // Invalidate HANYA pixhawk baru, tapi JANGAN reset cooldown
        // supaya tidak langsung flood saat switch
        switch (cmd.target_pixhawk)
        {
        case BC_ALL:
            ph_state_[1].arming = -1;
            ph_state_[1].mode = -1;
            ph_state_[2].arming = -1;
            ph_state_[2].mode = -1;
            break;
        case BC_PIX1:
            ph_state_[1].arming = -1;
            ph_state_[1].mode = -1;
            break;
        case BC_PIX2:
            ph_state_[2].arming = -1;
            ph_state_[2].mode = -1;
            break;
        }
        last_target_pixhawk_ = cmd.target_pixhawk;
    }

    // ── Apply hanya ke target aktif ───────────────────────────
    switch (cmd.target_pixhawk)
    {
    case BC_ALL:
        apply_arming(1);
        apply_arming(2);
        apply_mode(1);
        apply_mode(2);
        break;
    case BC_PIX1:
        apply_arming(1);
        apply_mode(1);
        break;
    case BC_PIX2:
        apply_arming(2);
        apply_mode(2);
        break;
    }

    // ── RC Override ───────────────────────────────────────────
    // auto rc_msg = buildRCOverride(cmd);
    // mavros_msgs::msg::OverrideRCIn rc_nochange;
    // for (auto &ch : rc_nochange.channels) ch = 65535;

    // switch (cmd.target_pixhawk)
    // {
    // case BC_ALL:
    //     rc_pub_ph1_->publish(rc_msg);
    //     rc_pub_ph2_->publish(rc_msg);
    //     break;
    // case BC_PIX1:
    //     rc_pub_ph1_->publish(rc_msg);
    //     rc_pub_ph2_->publish(rc_nochange);
    //     break;
    // case BC_PIX2:
    //     rc_pub_ph1_->publish(rc_nochange);
    //     rc_pub_ph2_->publish(rc_msg);
    //     break;
    // }
    auto rc_msg = buildRCOverride(cmd);
    mavros_msgs::msg::OverrideRCIn rc_nochange;
    for (auto &ch : rc_nochange.channels)
        ch = 65535;

    // ── Simpan RC terakhir yang valid ─────────────────────────
    switch (cmd.target_pixhawk)
    {
    case BC_ALL:
        last_valid_rc_ph1_ = rc_msg;
        last_valid_rc_ph2_ = rc_msg;
        break;
    case BC_PIX1:
        last_valid_rc_ph1_ = rc_msg;
        break;
    case BC_PIX2:
        last_valid_rc_ph2_ = rc_msg;
        break;
    }
    has_valid_rc_ = true;

    // ── Publish RC ────────────────────────────────────────────
    switch (cmd.target_pixhawk)
    {
    case BC_ALL:
        rc_pub_ph1_->publish(rc_msg);
        rc_pub_ph2_->publish(rc_msg);
        break;
    case BC_PIX1:
        rc_pub_ph1_->publish(rc_msg);
        rc_pub_ph2_->publish(rc_nochange);
        break;
    case BC_PIX2:
        rc_pub_ph1_->publish(rc_nochange);
        rc_pub_ph2_->publish(rc_msg);
        break;
    }
}
