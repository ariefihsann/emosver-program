/**
 * @file vision_node.hpp
 * @brief Vision Node — Capture, proses, dan publish 2 frame kamera ke basestation
 *
 * ALUR (optimized):
 *   /dev/video0 → [thread capture 0] → grab/retrieve (+ optional encode) → slot terbaru
 *   /dev/video1 → [thread capture 1] → grab/retrieve (+ optional encode) → slot terbaru
 *       → timer publish @15fps → ambil slot terbaru tiap kamera → publish
 *
 * PERUBAHAN UTAMA vs versi awal:
 *   1. Capture dipindah ke thread terpisah per kamera — kamera lambat/stuck
 *      tidak lagi memblokir kamera lain atau timer ROS.
 *   2. MJPEG hardware passthrough: jika kamera mendukung output MJPG native,
 *      kita ambil bytestream JPEG langsung dari device (CAP_PROP_CONVERT_RGB=0),
 *      tanpa decode ke BGR lalu re-encode dengan cv::imencode. Ini adalah
 *      penghemat CPU terbesar. Fallback otomatis ke decode+encode software
 *      jika device tidak mendukung MJPG.
 *   3. Timer publish men-decouple rate publish (15fps) dari rate capture —
 *      "latest frame wins", tidak pernah menumpuk backlog.
 *
 * QoS: BEST_EFFORT + VOLATILE — frame drop OK, jangan block sistem
 */

#pragma once

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>

#include <opencv2/opencv.hpp>

#include <array>
#include <atomic>
#include <chrono>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

// ============================================================
//  KONSTANTA
// ============================================================

constexpr int CAM_WIDTH = 640;
constexpr int CAM_HEIGHT = 480;

// Target publish rate. Capture thread boleh jalan lebih cepat dari ini
// (mis. kamera native 30fps), tapi kita hanya publish 15 frame/detik agar
// bandwidth & CPU encode/publish stabil.
constexpr int CAM_FPS = 15;
constexpr int JPEG_QUALITY = 80; // 0-100, tradeoff kualitas vs bandwidth (dipakai hanya utk fallback software encode)

// Interval publish dalam microsecond biar tidak ada rounding-drift seperti
// 1000/15 = 66 (harusnya 66.67) yang lama-lama bikin actual FPS meleset.
constexpr int64_t PUBLISH_US = 1'000'000 / CAM_FPS;

// Timeout reconnect kamera jika gagal buka (ms)
constexpr int CAM_RETRY_MS = 2000;

// ============================================================
//  STRUCT: Konfigurasi per kamera
// ============================================================

struct CameraConfig
{
    int device_id;               ///< Index /dev/videoX
    std::string topic;           ///< Topic publish
    std::string frame_id;        ///< Frame ID untuk header
    bool try_mjpeg_passthrough;  ///< Coba minta stream MJPG langsung dari hardware
};

// ============================================================
//  STRUCT: State per kamera (dipakai oleh capture thread)
// ============================================================

struct CameraState
{
    cv::VideoCapture cap{};
    std::atomic<bool> opened{false};
    bool mjpeg_passthrough_active = false;

    std::atomic<uint64_t> frame_count{0};
    std::atomic<uint64_t> drop_count{0};

    std::chrono::steady_clock::time_point last_retry{};

    // --- FPS aktual capture thread (bukan publish rate) ---
    int fps_count = 0;
    double fps = 0.0;
    std::chrono::steady_clock::time_point fps_last_time{};
    std::chrono::steady_clock::time_point last_frame{};

    // --- Slot "frame/msg terbaru siap publish" (producer-consumer) ---
    std::mutex slot_mutex;
    sensor_msgs::msg::CompressedImage::UniquePtr latest_msg;
    bool has_new_frame = false;
};

// ============================================================
//  KELAS: RovVision
// ============================================================

class RovVision : public rclcpp::Node
{
public:
    explicit RovVision(int rov_id = 2);
    ~RovVision();

private:
    int rov_id_;

    // --- QoS ---
    rclcpp::QoS qos_cam_{rclcpp::QoS(rclcpp::KeepLast(1))};

    // --- Publishers ---
    std::array<rclcpp::Publisher<sensor_msgs::msg::CompressedImage>::SharedPtr, 2>
        pub_cam_{};

    // --- Timer publish (hanya menarik frame terbaru & publish, tidak capture) ---
    rclcpp::TimerBase::SharedPtr timer_publish_;
    rclcpp::TimerBase::SharedPtr timer_stats_;

    // --- Konfigurasi kamera ---
    std::array<CameraConfig, 2> cam_config_{};

    // --- State kamera (tiap elemen dipegang bersama oleh 1 capture thread) ---
    // unique_ptr karena CameraState berisi std::mutex (non-copyable/non-movable)
    std::array<std::unique_ptr<CameraState>, 2> cam_state_{};

    // --- Capture threads ---
    std::array<std::thread, 2> capture_threads_{};
    std::atomic<bool> running_{false};

    // --- JPEG encode params (fallback software encode) ---
    std::vector<int> jpeg_params_;

    // --- Init ---
    void initQoS();
    void initCameras();
    void initPublishers();
    void initTimers();
    void startCaptureThreads();

    bool openCamera(int idx);
    static std::string fourccToString(int fourcc);

    // --- Capture thread loop (jalan bebas, tidak terikat timer) ---
    void captureLoop(int idx);
    bool captureAndPackage(int idx, sensor_msgs::msg::CompressedImage::UniquePtr &out);

    // --- Publish timer callback (@15fps, hanya ambil slot terbaru) ---
    void onPublish();
    void onStatsLog();

    // === PLACEHOLDER: Proses frame sebelum dikirim (hanya jalan di jalur
    // software-encode, karena jalur MJPEG passthrough tidak pernah decode
    // ke cv::Mat — kalau butuh overlay/inference, set try_mjpeg_passthrough
    // = false untuk kamera itu) ===
    void processFrame(int cam_idx, cv::Mat &frame);
};