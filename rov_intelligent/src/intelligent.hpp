/**
 * @file rov_node.hpp
 * @brief ROV Node — Header Utama
 * @details Definisi konstanta, struct data, dan deklarasi kelas utama RovIntelligent.
 *
 * ARSITEKTUR ROV:
 *
 *   [Embedded Node]  ──► /rov/internal/embedded  ──►┐
 *                                                    ├──► BrokerNode ──► /rov/telemetry{id} ──► Basestation
 *   [Vision Node]    ──► /rov/internal/vision    ──►┘
 *
 *   Basestation ──► /base/cmd_rov{id} ──► RovIntelligent (subscribe + proses command)
 *
 * FILE STRUCTURE:
 *   rov_node.hpp         — header utama (ini)
 *   rov_node.cpp         — implementasi RovIntelligent (subscribe command, publish telemetri)
 *   broker.hpp/cpp       — BrokerNode (agregasi data embedded + vision → telemetri)
 *   main.cpp             — entry point, executor
 */

#pragma once

#include <rclcpp/rclcpp.hpp>

#include <memory>
#include <string>
#include <cstdint>

#include "mavros_msgs/msg/override_rc_in.hpp"
#include "mavros_msgs/srv/command_bool.hpp"
#include "mavros_msgs/srv/set_mode.hpp"

// Messages eksternal (basestation ↔ ROV)
#include "rov_comm/msg/rov_telemetry.hpp"
#include "rov_comm/msg/base_command.hpp"

// Messages internal ROV (embedded ↔ broker, vision ↔ broker)
#include "rov_comm/msg/embedded_data.hpp"
#include "rov_comm/msg/vision_data.hpp"

#include <nav_msgs/msg/odometry.hpp>

#include <chrono>
#include <memory>
#include <mutex>
#include <atomic>
#include <string>
#include <deque>
#include <functional>
#include <algorithm>
#include <cmath>

#define MANUAL_OP 0
#define AUTONOMUS_OP 1

#define HANDLER_JOY 0
#define HANDLER_GCS 1

#define DISARM 0
#define ARM 1

#define BC_ALL 0
#define BC_PIX1 1
#define BC_PIX2 2

#define SATU 0
#define DUA 1
#define TIGA 2
#define EMPAT 3
#define LIMA 4
#define ENAM 5
#define TUJUH 6
#define DELAPAN 7

using namespace std::chrono_literals;
using Clock = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<Clock>;
// ============================================================
//  KONSTANTA KONFIGURASI ROV
// ============================================================

/// ID ROV ini (1-4). Ganti sesuai unit ROV yang di-deploy.
/// Bisa juga di-set via ROS2 parameter saat launch.
constexpr int ROV_ID = 1;

/// Frekuensi publish telemetri ke basestation (ms)
constexpr int ROV_PUBLISH_MS = 10;

constexpr int ROV_MAINLOOP = 20;

/// Timeout command dari basestation — jika tidak ada command
/// selama ini, ROV masuk safe mode (hold position)
constexpr double CMD_TIMEOUT_SEC = 0.5;

/// Threshold jitter warning untuk incoming command (ms)
constexpr double CMD_JITTER_WARN_MS = 20.0;

/// Jumlah sample rolling average untuk statistik
constexpr int STATS_WINDOW = 50;

// ---- ArduSub default RC channel indices (0-based array positions) ----
static constexpr int CH_PITCH = 0;    // channel 1: pitch
static constexpr int CH_ROLL = 1;     // channel 2: roll
static constexpr int CH_THROTTLE = 2; // channel 3: vertical
static constexpr int CH_YAW = 3;      // channel 4: yaw
static constexpr int CH_FORWARD = 4;  // channel 5: forward
static constexpr int CH_LATERAL = 5;  // channel 6: lateral
static constexpr int CH_MAIN_7 = 6;   // channel 7: camera pan
static constexpr int CH_MAIN_8 = 7;   // channel 8: camera tilt
static constexpr int CH_AUX1 = 8;
static constexpr int CH_AUX2 = 9;
static constexpr int CH_AUX3 = 10;
static constexpr int CH_AUX4 = 11;
static constexpr int CH_AUX5 = 12;
static constexpr int CH_AUX6 = 13;
static constexpr int CH_CAM_PAN = 14;
static constexpr int CH_CAM_tilt = 15;

static constexpr int PWM_NEUTRAL = 1500;
static constexpr int PWM_RANGE = 400; // gives 1100-1900; widen toward 500 for full 1000-2000

// ============================================================
//  ENUM: STATE ROV
// ============================================================

enum class RovMode : uint8_t
{
    IDLE = 0,      ///< Tidak ada command / inisialisasi
    MANUAL = 1,    ///< Dikontrol langsung dari GUI
    AUTO = 2,      ///< Misi otomatis
    RETURN = 3,    ///< Return to surface
    ESTOP = 4,     ///< Emergency stop aktif
    SAFE = 5,      ///< Safe mode: command timeout, hold position
    STABILIZE = 6, ///< Stabilize mode
    DEPTH_HOLD = 7 ///< Depth hold mode
};

// ============================================================
//  STRUCT: Data command dari basestation
// ============================================================

struct CommandData
{
    int target_pixhawk = 0;
    int mode = -1;  ///< 0=MANUAL, 1=AUTO, 2=RETURN
    int state = -1; ///< 0=IDLE, 1=RUNNING, 2=PAUSED
    int arming = 0; ///< 0=DISARMED, 1=ARMED

    float cmd_forward = 1500.0f;
    float cmd_lateral = 1500.0f;
    float cmd_throttle = 1500.0f;

    float thruster[6] = {1500.0f}; // thrust untuk 6 thruster

    float cmd_yaw = 1500.0f;
    float cmd_pitch = 1500.0f;
    float cmd_roll = 1500.0f;

    int mission_state = -1;

    float joy_left_x = 0.0f;
    float joy_left_y = 0.0f;
    float joy_right_x = 0.0f;
    float joy_right_y = 0.0f;

    bool joy_cross = false;
    bool joy_circle = false;
    bool joy_square = false;
    bool joy_triangle = false;
    bool joy_l1 = false;
    bool joy_r1 = false;
    float joy_l2 = 0.0f;
    float joy_r2 = 0.0f;
    bool joy_l3 = false;
    bool joy_r3 = false;
    bool joy_l2_btn = false;
    bool joy_r2_btn = false;
    bool joy_select = false;
    bool joy_start = false;
    bool joy_home = false;
    float joy_dpad_x = 0.0f;
    float joy_dpad_y = 0.0f;

    bool e_stop = false;

    int controller_handler = HANDLER_JOY;

    float gripper[2] = {1500.0f, 1500.0f};

    std::chrono::steady_clock::time_point last_rx{};
    bool has_data = false;

    // Statistik
    uint64_t total_rx = 0;
    uint64_t jitter_count = 0;
    uint64_t timeout_count = 0;
    double jitter_ms = 0.0;
    std::deque<double> jitter_window{};

    // TODO: Tambah field command lain sesuai aktuator ROV
    // bool  gripper_open = false;
    // float camera_tilt  = 0.0f;
};

// ============================================================
//  STRUCT: Data sensor embedded (dari EmbeddedNode / BrokerNode)
// ============================================================

struct EmbeddedSensorData
{
    // Posisi & orientasi (dari IMU / DVL)
    float pos_x = 0.0f;
    float pos_y = 0.0f;
    float pos_z = 0.0f;
    float heading = 0.0f;
    float depth = 0.0f;
    float roll = 0.0f;
    float pitch = 0.0f;

    // Baterai
    float battery_v = 0.0f;
    float battery_pct = 0.0f;

    // Status
    bool arm_status = false;

    // ── Realsense T265 ───────────────────────────────────
    float rs_pos_x = 0.0f; // posisi X dari T265 (meter)
    float rs_pos_y = 0.0f;
    float rs_pos_z = 0.0f;
    float rs_roll = 0.0f; // derajat
    float rs_pitch = 0.0f;
    float rs_yaw = 0.0f;
    bool rs_valid = false;

    std::chrono::steady_clock::time_point last_update{};
    bool valid = false;
};

// ============================================================
//  STRUCT: Data dari vision node (dari VisionNode / BrokerNode)
// ============================================================

struct VisionData
{
    // TODO: Isi sesuai output vision pipeline ROV
    // Contoh:
    // bool  object_detected = false;
    // float object_x        = 0.0f;
    // float object_y        = 0.0f;
    // float object_dist     = 0.0f;
    // int   object_class    = 0;

    std::chrono::steady_clock::time_point last_update{};
    bool valid = false;
};

// ============================================================
//  KELAS UTAMA: RovIntelligent
//  Tugas: subscribe command dari basestation, publish telemetri
// ============================================================

class RovIntelligent : public rclcpp::Node
{
public:
    explicit RovIntelligent(int rov_id = ROV_ID);
    ~RovIntelligent();

    // Dipanggil oleh BrokerNode untuk update data sensor
    void updateEmbeddedData(const EmbeddedSensorData &data);
    void updateVisionData(const VisionData &data);

private:
    struct RealsenseData
    {
        float pos_x = 0.0f;
        float pos_y = 0.0f;
        float pos_z = 0.0f;
        float roll = 0.0f;
        float pitch = 0.0f;
        float yaw = 0.0f;
        bool valid = false;
        std::chrono::steady_clock::time_point last_update{};
    } rs_data_{};

    bool prev_arm = false;
    bool prev_disarm = false;
    uint8_t prev_mode = 0;

    // --- Identitas ---
    int rov_id_;

    // int last_arming_ = -1; // -1 = belum pernah terima
    // int last_mode_ = -1;

    // int last_target_pixhawk_ = -1;
    struct PixhawkState
    {
        int arming = -1;
        int mode = -1;
        std::chrono::steady_clock::time_point last_arming_call{};
        std::chrono::steady_clock::time_point last_mode_call{};
    };
    PixhawkState ph_state_[3];
    int last_target_pixhawk_ = -1;
    static constexpr int SERVICE_COOLDOWN_MS = 1500;

    // Tambah — simpan last valid RC untuk di-hold saat timeout
    mavros_msgs::msg::OverrideRCIn last_valid_rc_ph1_{};
    mavros_msgs::msg::OverrideRCIn last_valid_rc_ph2_{};
    bool has_valid_rc_ = false;

    // Timeout behavior config
    enum class TimeoutBehavior : uint8_t
    {
        NEUTRAL = 0, // kirim 1500 (thruster stop) — default lama
        HOLD = 1,    // tahan RC terakhir (65535 no-change)
        DISARMING = 2,  // disarm pixhawk
    };
    static constexpr TimeoutBehavior TIMEOUT_BEHAVIOR = TimeoutBehavior::HOLD;

    // Command terbaru dari basestation
    std::mutex cmd_mutex_;
    rov_comm::msg::BaseCommand::SharedPtr latest_cmd_{nullptr};

    // --- QoS ---
    rclcpp::QoS qos_cmd_{rclcpp::QoS(1)};   // command dari basestation
    rclcpp::QoS qos_telem_{rclcpp::QoS(1)}; // telemetri ke basestation

    // --- Subscriber: command dari basestation ---
    rclcpp::Subscription<rov_comm::msg::BaseCommand>::SharedPtr sub_cmd_;
    // ── Realsense T265 ───────────────────────────────────────
    rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr sub_realsense_;

    // --- Publisher: telemetri ke basestation ---
    rclcpp::Publisher<rov_comm::msg::RovTelemetry>::SharedPtr pub_telemetry_;
    rclcpp::Publisher<mavros_msgs::msg::OverrideRCIn>::SharedPtr rc_pub_ph1_;
    rclcpp::Publisher<mavros_msgs::msg::OverrideRCIn>::SharedPtr rc_pub_ph2_;

    // Arming clients
    rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr arming_client_ph1_;
    rclcpp::Client<mavros_msgs::srv::CommandBool>::SharedPtr arming_client_ph2_;

    // Set mode clients
    rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr set_mode_client_ph1_;
    rclcpp::Client<mavros_msgs::srv::SetMode>::SharedPtr set_mode_client_ph2_;

    // --- Timers ---
    rclcpp::TimerBase::SharedPtr timer_publish_;  // publish telemetri periodik
    rclcpp::TimerBase::SharedPtr timer_watchdog_; // cek timeout command
    rclcpp::TimerBase::SharedPtr timer_stats_;    // log statistik
    rclcpp::TimerBase::SharedPtr timer_main_;     // log statistik

    mavros_msgs::msg::OverrideRCIn buildRCOverride(const CommandData &msg);
    mavros_msgs::msg::OverrideRCIn ph1_neutral_msg();
    mavros_msgs::msg::OverrideRCIn ph2_neutral_msg();

    // --- Data (dilindungi mutex) ---
    mutable std::mutex data_mutex_;
    mutable std::mutex rs_mutex_;

    CommandData cmd_data_{};
    EmbeddedSensorData sensor_data_{};
    VisionData vision_data_{};

    // --- State ---
    std::atomic<RovMode> current_mission_{RovMode::IDLE};
    std::atomic<bool> e_stop_active_{false};
    std::atomic<bool> cmd_timeout_{false};

    // --- Jitter timer publish ---
    std::chrono::steady_clock::time_point last_publish_time_{};
    bool first_publish_ = true;

    // --- Private methods ---
    void initQoS();
    void initSubscription();
    void initPublisher();
    void initClient();
    void initTimers();
    void initRealsenseSubscription();

    // Callback command dari basestation
    void callbackCommand(const rov_comm::msg::BaseCommand::SharedPtr msg);

    // Timer handlers
    void onPublishTelemetry();
    void onWatchdog();
    void onStatsLog();

    // Helpers
    void applyCommand();  ///< Terapkan command ke aktuator ROV
    void enterSafeMode(); ///< Masuk safe mode saat timeout
    void fillTelemetryMsg(rov_comm::msg::RovTelemetry &msg);
    const char *modeToStr(RovMode m) const;

    void call_arming_service(bool arm, int target);
    void call_set_mode_service(const std::string &mode, int target);
    void publish_rc_override(float vel);

    void MainLoop();

    void fullAutonomus();

    void publishControl(const CommandData &cmd);

    void processAllData();

    void applyTimeoutBehavior();

    static void quaternionToEuler(
        double qx, double qy, double qz, double qw,
        float &roll, float &pitch, float &yaw);

    // TIMER
    TimePoint now_time_;
    double timer_time_ms_ = 0.0;
    bool once_time_ = false;
    bool flag_time_ = false;

    bool counterTime(float duration_ms)
    {
        if (!once_time_)
        {
            now_time_ = Clock::now();
            once_time_ = true;
            flag_time_ = false;
            timer_time_ms_ = 0.0;
        }

        if (!flag_time_)
        {
            auto curr_time = Clock::now();
            // Calculate elapsed time directly in milliseconds
            timer_time_ms_ = std::chrono::duration<double, std::milli>(curr_time - now_time_).count();

            if (timer_time_ms_ >= duration_ms)
            {
                flag_time_ = true;
            }
        }

        return flag_time_;
    }

    void resetTime()
    {
        once_time_ = false;
        flag_time_ = false;
        timer_time_ms_ = 0.0;
    }
};