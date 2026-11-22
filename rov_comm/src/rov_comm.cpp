#include "rov_comm.hpp"

// ============================================================
//  CONSTRUCTOR
// ============================================================

RovNode::RovNode(int rov_id)
    : Node("rov_comm_" + std::to_string(rov_id)), rov_id_(rov_id)
{
    RCLCPP_INFO(get_logger(),
                "=== ROV Node %d Starting ===", rov_id_);

    initQoS();
    initSubscription();
    initPublisher();
    initTimers();

    last_publish_time_ = std::chrono::steady_clock::now();

    RCLCPP_INFO(get_logger(),
                "=== ROV-%d Ready | Publish=%d ms | CmdTimeout=%.0f ms ===",
                rov_id_, ROV_PUBLISH_MS, CMD_TIMEOUT_SEC * 1000.0);
}

// ============================================================
//  DESTRUCTOR
// ============================================================

RovNode::~RovNode()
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

void RovNode::initQoS()
{
    // Command dari basestation: BEST_EFFORT + VOLATILE
    // Harus sama persis dengan publisher di strategy node basestation
    qos_cmd_ = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_cmd_.best_effort();
    qos_cmd_.durability_volatile();
    qos_cmd_.deadline(std::chrono::milliseconds(20));
    qos_cmd_.liveliness(RMW_QOS_POLICY_LIVELINESS_AUTOMATIC);
    qos_cmd_.liveliness_lease_duration(std::chrono::milliseconds(200));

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

void RovNode::initSubscription()
{
    std::string topic = "/base/cmd_rov" + std::to_string(rov_id_);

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
            enterSafeMode();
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
        std::bind(&RovNode::callbackCommand, this, std::placeholders::_1),
        opts);

    RCLCPP_INFO(get_logger(), "[SUB] %s", topic.c_str());
}

// ============================================================
//  INIT: Publisher telemetri ke basestation
// ============================================================

void RovNode::initPublisher()
{
    std::string topic = "/rov/telemetry" + std::to_string(rov_id_);

    pub_telemetry_ = this->create_publisher<rov_comm::msg::RovTelemetry>(
        topic, qos_telem_);

    RCLCPP_INFO(get_logger(), "[PUB] %s", topic.c_str());
}

// ============================================================
//  INIT: Timers
// ============================================================

void RovNode::initTimers()
{
    // Timer utama: publish telemetri
    timer_publish_ = this->create_wall_timer(
        std::chrono::milliseconds(ROV_PUBLISH_MS),
        std::bind(&RovNode::onPublishTelemetry, this));

    // Watchdog: cek timeout command dari basestation
    timer_watchdog_ = this->create_wall_timer(
        50ms,
        std::bind(&RovNode::onWatchdog, this));

    // Log statistik tiap 5 detik
    timer_stats_ = this->create_wall_timer(
        5s,
        std::bind(&RovNode::onStatsLog, this));

    RCLCPP_INFO(get_logger(),
                "[TIMER] Publish=%d ms | Watchdog=50 ms | Stats=5 s",
                ROV_PUBLISH_MS);
}

// ============================================================
//  CALLBACK: Command dari basestation
// ============================================================

void RovNode::callbackCommand(const rov_comm::msg::BaseCommand::SharedPtr msg)
{
    auto now = std::chrono::steady_clock::now();

    std::lock_guard<std::mutex> lock(data_mutex_);

    // --- Hitung jitter antar command ---
    if (cmd_data_.has_data)
    {
        double dt_ms = std::chrono::duration<double, std::milli>(
                           now - cmd_data_.last_rx)
                           .count();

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

    // Reset timeout flag karena data baru masuk
    cmd_timeout_.store(false, std::memory_order_relaxed);

    // --- Update mode ROV ---
    switch (msg->mission_state)
    {
    case 0:
        current_mission_.store(RovMode::MANUAL, std::memory_order_relaxed);
        break;
    case 1:
        current_mission_.store(RovMode::AUTO, std::memory_order_relaxed);
        break;
    default:
        current_mission_.store(RovMode::IDLE, std::memory_order_relaxed);
        break;
    }

    // --- Update data command ---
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

    // --- Terapkan command ke aktuator ---
    applyCommand();
}

// ============================================================
//  TIMER: Publish Telemetri ke Basestation
// ============================================================

void RovNode::onPublishTelemetry()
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

void RovNode::onWatchdog()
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
                         "[WATCHDOG] Command TIMEOUT! %.0f ms tanpa data (total=%lu) — SAFE MODE",
                         dt_sec * 1000.0,
                         static_cast<unsigned long>(cmd_data_.timeout_count));

            enterSafeMode();
        }
    }
}

// ============================================================
//  TIMER: Log Statistik
// ============================================================

void RovNode::onStatsLog()
{
    auto mode = current_mission_.load(std::memory_order_relaxed);

    // Baca data tanpa lock (hanya logging, toleran sedikit stale)
    RCLCPP_INFO(get_logger(),
                "──────────── ROV-%d Status ────────────", rov_id_);
    RCLCPP_INFO(get_logger(),
                "  Mode   : %s | E-Stop: %s | Timeout: %s",
                modeToStr(mode),
                e_stop_active_.load() ? "ACTIVE" : "off",
                cmd_timeout_.load() ? "YES" : "no");
    RCLCPP_INFO(get_logger(),
                "  CMD    : RX=%lu | Jitter=%lu | Timeout=%lu | last_jitter=%.2f ms",
                static_cast<unsigned long>(cmd_data_.total_rx),
                static_cast<unsigned long>(cmd_data_.jitter_count),
                static_cast<unsigned long>(cmd_data_.timeout_count),
                cmd_data_.jitter_ms);
    RCLCPP_INFO(get_logger(),
                "  Sensor : embedded=%s | vision=%s",
                sensor_data_.valid ? "OK" : "NO DATA",
                vision_data_.valid ? "OK" : "NO DATA");
    RCLCPP_INFO(get_logger(),
                "  Pos    : x=%.2f y=%.2f depth=%.2f heading=%.1f°",
                sensor_data_.pos_x, sensor_data_.pos_y,
                sensor_data_.depth, sensor_data_.heading);
    RCLCPP_INFO(get_logger(),
                "  Battery: %.1f V (%.1f%%)",
                sensor_data_.battery_v, sensor_data_.battery_pct);
    RCLCPP_INFO(get_logger(),
                "───────────────────────────────────────");
}

// ============================================================
//  LOGIC: Terapkan command ke aktuator ROV
// ============================================================

void RovNode::applyCommand()
{
    // Cek E-Stop — tidak perlu lock karena atomic
    if (e_stop_active_.load(std::memory_order_relaxed))
    {
        // hal_thruster_stop_all();
        return;
    }

    printf("[ROV] Apply command: mission=%s | mode=%d | state=%d | arming=%d | forward=%.2f | lateral=%.2f | throttle=%.2f | yaw=%.2f | pitch=%.2f | roll=%.2f\n",
           modeToStr(current_mission_.load(std::memory_order_relaxed)),
           cmd_data_.mode, cmd_data_.state, cmd_data_.arming,
           cmd_data_.cmd_forward, cmd_data_.cmd_lateral, cmd_data_.cmd_throttle,
           cmd_data_.cmd_yaw, cmd_data_.cmd_pitch, cmd_data_.cmd_roll);
    printf("[ROV] Thruster: [%.2f, %.2f, %.2f, %.2f, %.2f, %.2f]\n",
           cmd_data_.thruster[0], cmd_data_.thruster[1], cmd_data_.thruster[2],
           cmd_data_.thruster[3], cmd_data_.thruster[4], cmd_data_.thruster[5]);
}

// ============================================================
//  LOGIC: Masuk Safe Mode
//  Dipanggil saat timeout atau liveliness loss
// ============================================================

void RovNode::enterSafeMode()
{
    current_mission_.store(RovMode::SAFE, std::memory_order_relaxed);
}

// ============================================================
//  HELPER: Isi pesan telemetri dari data lokal
// ============================================================

void RovNode::fillTelemetryMsg(rov_comm::msg::RovTelemetry &msg)
{
    std::lock_guard<std::mutex> lock(data_mutex_);

    // Header — timestamp diisi oleh ROV (untuk kalkulasi latency di basestation)
    msg.header.stamp = this->now();
    msg.header.frame_id = "rov_" + std::to_string(rov_id_);

    // Data sensor dari embedded (via broker)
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
}

// ============================================================
//  PUBLIC: Update data dari BrokerNode (thread-safe)
// ============================================================

void RovNode::updateEmbeddedData(const EmbeddedSensorData &data)
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    sensor_data_ = data;
}

void RovNode::updateVisionData(const VisionData &data)
{
    std::lock_guard<std::mutex> lock(data_mutex_);
    vision_data_ = data;
}

// ============================================================
//  HELPER: Mode ke string
// ============================================================

const char *RovNode::modeToStr(RovMode m) const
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
