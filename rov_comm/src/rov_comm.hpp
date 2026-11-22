/**
 * @file rov_node.hpp
 * @brief ROV Node — Header Utama
 * @details Definisi konstanta, struct data, dan deklarasi kelas utama RovNode.
 *
 * ARSITEKTUR ROV:
 *
 *   [Embedded Node]  ──► /rov/internal/embedded  ──►┐
 *                                                    ├──► BrokerNode ──► /rov/telemetry{id} ──► Basestation
 *   [Vision Node]    ──► /rov/internal/vision    ──►┘
 *
 *   Basestation ──► /base/cmd_rov{id} ──► RovNode (subscribe + proses command)
 *
 * FILE STRUCTURE:
 *   rov_node.hpp         — header utama (ini)
 *   rov_node.cpp         — implementasi RovNode (subscribe command, publish telemetri)
 *   broker.hpp/cpp       — BrokerNode (agregasi data embedded + vision → telemetri)
 *   main.cpp             — entry point, executor
 */

#pragma once

#include <rclcpp/rclcpp.hpp>

// Messages eksternal (basestation ↔ ROV)
#include "rov_comm/msg/rov_telemetry.hpp"
#include "rov_comm/msg/base_command.hpp"

// Messages internal ROV (embedded ↔ broker, vision ↔ broker)
#include "rov_comm/msg/embedded_data.hpp"
#include "rov_comm/msg/vision_data.hpp"

#include <chrono>
#include <memory>
#include <mutex>
#include <atomic>
#include <string>
#include <deque>
#include <functional>

using namespace std::chrono_literals;

// ============================================================
//  KONSTANTA KONFIGURASI ROV
// ============================================================

/// ID ROV ini (1-4). Ganti sesuai unit ROV yang di-deploy.
/// Bisa juga di-set via ROS2 parameter saat launch.
constexpr int ROV_ID = 1;

/// Frekuensi publish telemetri ke basestation (ms)
constexpr int ROV_PUBLISH_MS = 10;

/// Timeout command dari basestation — jika tidak ada command
/// selama ini, ROV masuk safe mode (hold position)
constexpr double CMD_TIMEOUT_SEC = 0.5;

/// Threshold jitter warning untuk incoming command (ms)
constexpr double CMD_JITTER_WARN_MS = 20.0;

/// Jumlah sample rolling average untuk statistik
constexpr int STATS_WINDOW = 50;

// ============================================================
//  ENUM: STATE ROV
// ============================================================

enum class RovMode : uint8_t
{
    IDLE    = 0,   ///< Tidak ada command / inisialisasi
    MANUAL  = 1,   ///< Dikontrol langsung dari GUI
    AUTO    = 2,   ///< Misi otomatis
    RETURN  = 3,   ///< Return to surface
    ESTOP   = 4,   ///< Emergency stop aktif
    SAFE    = 5,   ///< Safe mode: command timeout, hold position
    STABILIZE = 6, ///< Stabilize mode
    DEPTH_HOLD = 7 ///< Depth hold mode
};

// ============================================================
//  STRUCT: Data command dari basestation
// ============================================================

struct CommandData
{
    int mode = -1; ///< 0=MANUAL, 1=AUTO, 2=RETURN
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

    std::chrono::steady_clock::time_point last_rx{};
    bool  has_data  = false;

    // Statistik
    uint64_t total_rx      = 0;
    uint64_t jitter_count  = 0;
    uint64_t timeout_count = 0;
    double   jitter_ms     = 0.0;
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
    float pos_x   = 0.0f;
    float pos_y   = 0.0f;
    float pos_z   = 0.0f;
    float heading = 0.0f;
    float depth   = 0.0f;
    float roll    = 0.0f;
    float pitch   = 0.0f;

    // Baterai
    float battery_v   = 0.0f;
    float battery_pct = 0.0f;

    // Status
    bool arm_status = false;

    // TODO: Tambah field sensor lain
    // float temperature  = 0.0f;
    // float current_a    = 0.0f;
    // bool  leak_detect  = false;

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
//  KELAS UTAMA: RovNode
//  Tugas: subscribe command dari basestation, publish telemetri
// ============================================================

class RovNode : public rclcpp::Node
{
public:
    explicit RovNode(int rov_id = ROV_ID);
    ~RovNode();

    // Dipanggil oleh BrokerNode untuk update data sensor
    void updateEmbeddedData(const EmbeddedSensorData &data);
    void updateVisionData(const VisionData &data);

private:
    // --- Identitas ---
    int rov_id_;

    // --- QoS ---
    rclcpp::QoS qos_cmd_  {rclcpp::QoS(1)};   // command dari basestation
    rclcpp::QoS qos_telem_{rclcpp::QoS(1)};   // telemetri ke basestation

    // --- Subscriber: command dari basestation ---
    rclcpp::Subscription<rov_comm::msg::BaseCommand>::SharedPtr sub_cmd_;

    // --- Publisher: telemetri ke basestation ---
    rclcpp::Publisher<rov_comm::msg::RovTelemetry>::SharedPtr pub_telemetry_;

    // --- Timers ---
    rclcpp::TimerBase::SharedPtr timer_publish_;    // publish telemetri periodik
    rclcpp::TimerBase::SharedPtr timer_watchdog_;   // cek timeout command
    rclcpp::TimerBase::SharedPtr timer_stats_;      // log statistik

    // --- Data (dilindungi mutex) ---
    mutable std::mutex  data_mutex_;
    CommandData         cmd_data_{};
    EmbeddedSensorData  sensor_data_{};
    VisionData          vision_data_{};

    // --- State ---
    std::atomic<RovMode> current_mission_{RovMode::IDLE};
    std::atomic<bool>    e_stop_active_{false};
    std::atomic<bool>    cmd_timeout_{false};

    // --- Jitter timer publish ---
    std::chrono::steady_clock::time_point last_publish_time_{};
    bool first_publish_ = true;

    // --- Private methods ---
    void initQoS();
    void initSubscription();
    void initPublisher();
    void initTimers();

    // Callback command dari basestation
    void callbackCommand(const rov_comm::msg::BaseCommand::SharedPtr msg);

    // Timer handlers
    void onPublishTelemetry();
    void onWatchdog();
    void onStatsLog();

    // Helpers
    void applyCommand();        ///< Terapkan command ke aktuator ROV
    void enterSafeMode();       ///< Masuk safe mode saat timeout
    void fillTelemetryMsg(rov_comm::msg::RovTelemetry &msg);
    const char* modeToStr(RovMode m) const;
};
