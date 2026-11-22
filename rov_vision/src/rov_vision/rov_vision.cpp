/**
 * @file vision_node.cpp
 * @brief Implementasi VisionNode (optimized for stable 15fps)
 */

#include "rov_vision.hpp"

// ============================================================
//  CONSTRUCTOR
// ============================================================

RovVision::RovVision(int rov_id)
    : Node("rov_vision_" + std::to_string(rov_id)), rov_id_(rov_id)
{
    RCLCPP_INFO(get_logger(), "=== Cam Publisher %d Starting ===", rov_id_);

    // JPEG encode params (dipakai hanya kalau MJPEG passthrough tidak tersedia)
    jpeg_params_ = {cv::IMWRITE_JPEG_QUALITY, JPEG_QUALITY};

    // Konfigurasi 2 kamera — try_mjpeg_passthrough=true berarti kita minta
    // device mengirim JPEG langsung dari hardware (jauh lebih murah di CPU).
    cam_config_[0] = {
        .device_id = 2,
        .topic = "cam1/compressed",
        .frame_id = "cam1",
        // false: cam1 butuh flip vertikal di processFrame(), yang cuma jalan
        // di jalur software-encode (perlu cv::Mat, bukan raw JPEG bytes).
        .try_mjpeg_passthrough = false};
    cam_config_[1] = {
        .device_id = 0, // 2
        .topic = "cam2/compressed",
        .frame_id = "cam2",
        .try_mjpeg_passthrough = true};

    for (auto &s : cam_state_)
        s = std::make_unique<CameraState>();

    initQoS();
    initCameras();
    initPublishers();
    startCaptureThreads();
    initTimers();

    RCLCPP_INFO(get_logger(),
                "=== Vision Node Ready | %dx%d | publish=%dfps | JPEG Q=%d ===",
                CAM_WIDTH, CAM_HEIGHT, CAM_FPS, JPEG_QUALITY);
}

// ============================================================
//  DESTRUCTOR
// ============================================================

RovVision::~RovVision()
{
    RCLCPP_INFO(get_logger(), "=== Cam Publisher Shutting Down ===");

    // Stop capture threads dulu sebelum release kamera
    running_ = false;
    for (auto &t : capture_threads_)
    {
        if (t.joinable())
            t.join();
    }

    for (int i = 0; i < 2; ++i)
    {
        auto &state = *cam_state_[i];
        if (state.cap.isOpened())
            state.cap.release();

        RCLCPP_INFO(get_logger(),
                    "[CAM%d] Total frames: %lu | Dropped: %lu",
                    i + 1,
                    static_cast<unsigned long>(state.frame_count.load()),
                    static_cast<unsigned long>(state.drop_count.load()));
    }
}

// ============================================================
//  INIT: QoS
// ============================================================

void RovVision::initQoS()
{
    // BEST_EFFORT: frame drop tidak masalah, jangan block DDS
    // depth=1: hanya butuh frame terbaru, buang yang lama
    qos_cam_ = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_cam_.best_effort();
    qos_cam_.durability_volatile();
}

// ============================================================
//  INIT: Buka kamera
// ============================================================

void RovVision::initCameras()
{
    for (int i = 0; i < 2; ++i)
    {
        if (!openCamera(i))
        {
            RCLCPP_WARN(get_logger(),
                        "[CAM%d] Gagal buka /dev/video%d — akan retry di capture thread",
                        i + 1, cam_config_[i].device_id);
        }
    }
}

std::string RovVision::fourccToString(int fourcc)
{
    char buf[5] = {
        static_cast<char>(fourcc & 0xFF),
        static_cast<char>((fourcc >> 8) & 0xFF),
        static_cast<char>((fourcc >> 16) & 0xFF),
        static_cast<char>((fourcc >> 24) & 0xFF),
        '\0'};
    return std::string(buf);
}

// bool RovVision::openCamera(int idx)
// {
//     auto &state = *cam_state_[idx];
//     auto &config = cam_config_[idx];

//     if (state.cap.isOpened())
//         state.cap.release();

//     // Buka device dengan V4L2 backend (lebih stabil di Linux)
//     state.cap.open(config.device_id, cv::CAP_V4L2);

//     if (!state.cap.isOpened())
//     {
//         state.opened = false;
//         return false;
//     }

//     if (config.try_mjpeg_passthrough)
//     {
//         // Minta device kirim MJPG native. HARUS di-set sebelum FRAME_WIDTH/HEIGHT
//         // di beberapa driver V4L2 supaya mode-nya kepilih dengan benar.
//         state.cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
//     }

//     // Set resolusi dan FPS
//     state.cap.set(cv::CAP_PROP_FRAME_WIDTH, CAM_WIDTH);
//     state.cap.set(cv::CAP_PROP_FRAME_HEIGHT, CAM_HEIGHT);
//     state.cap.set(cv::CAP_PROP_FPS, CAM_FPS);

//     // Buffer size 1: ambil frame terbaru, hindari lag dari buffer lama
//     state.cap.set(cv::CAP_PROP_BUFFERSIZE, 1);

//     // Cek apakah device benar-benar kasih MJPG. Kalau iya, matikan konversi
//     // RGB internal OpenCV supaya retrieve() balikin RAW JPEG bytes, bukan
//     // hasil decode ke BGR (yang nantinya mau kita encode ulang — boros CPU).
//     int actual_fourcc = static_cast<int>(state.cap.get(cv::CAP_PROP_FOURCC));
//     std::string fourcc_str = fourccToString(actual_fourcc);

//     state.mjpeg_passthrough_active = false;
//     if (config.try_mjpeg_passthrough && fourcc_str == "MJPG")
//     {
//         state.cap.set(cv::CAP_PROP_CONVERT_RGB, 0);
//         state.mjpeg_passthrough_active = true;
//     }

//     // Verifikasi resolusi aktual
//     int actual_w = static_cast<int>(state.cap.get(cv::CAP_PROP_FRAME_WIDTH));
//     int actual_h = static_cast<int>(state.cap.get(cv::CAP_PROP_FRAME_HEIGHT));

//     state.opened = true;

//     RCLCPP_INFO(get_logger(),
//                 "[CAM%d] /dev/video%d opened | actual=%dx%d | fourcc=%s | "
//                 "mjpeg_passthrough=%s | topic=%s",
//                 idx + 1, config.device_id, actual_w, actual_h, fourcc_str.c_str(),
//                 state.mjpeg_passthrough_active ? "YES (hemat CPU)" : "no (software encode)",
//                 config.topic.c_str());

//     return true;
// }

bool RovVision::openCamera(int idx)
{
    auto &state = *cam_state_[idx];
    auto &config = cam_config_[idx];

    if (state.cap.isOpened())
        state.cap.release();

    // Buka device dengan V4L2 backend (lebih stabil di Linux)
    state.cap.open(config.device_id, cv::CAP_V4L2);

    if (!state.cap.isOpened())
    {
        state.opened = false;
        return false;
    }

    if (config.try_mjpeg_passthrough)
    {
        state.cap.set(cv::CAP_PROP_FOURCC, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'));
    }

    // Set resolusi dan FPS
    state.cap.set(cv::CAP_PROP_FRAME_WIDTH, CAM_WIDTH);
    state.cap.set(cv::CAP_PROP_FRAME_HEIGHT, CAM_HEIGHT);
    state.cap.set(cv::CAP_PROP_FPS, CAM_FPS);
    state.cap.set(cv::CAP_PROP_BUFFERSIZE, 1);

    int actual_fourcc = static_cast<int>(state.cap.get(cv::CAP_PROP_FOURCC));
    std::string fourcc_str = fourccToString(actual_fourcc);

    state.mjpeg_passthrough_active = false;
    if (config.try_mjpeg_passthrough && fourcc_str == "MJPG")
    {
        state.cap.set(cv::CAP_PROP_CONVERT_RGB, 0);
        state.mjpeg_passthrough_active = true;
    }

    // Verifikasi resolusi aktual
    int actual_w = static_cast<int>(state.cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int actual_h = static_cast<int>(state.cap.get(cv::CAP_PROP_FRAME_HEIGHT));

    // =========================================================
    // TEMUKAN BARIS INI:
    state.opened = true;

    // LALU PASTE KODE V4L2-CTL DI BAWAH SINI:
    // =========================================================
    // =========================================================
    // HARDWARE TWEAKS VIA V4L2-CTL
    // =========================================================
    std::string device_path = "/dev/video" + std::to_string(config.device_id);

    // Jika ini adalah kamera Tecgear (device_id == 0)
    if (config.device_id == 0)
    {
        // LANGKAH 1: Matikan mode Auto terlebih dahulu
        std::string cmd_auto_off = "v4l2-ctl -d " + device_path +
                                   " -c focus_automatic_continuous=0" +
                                   " -c auto_exposure=1";
        system(cmd_auto_off.c_str());

        // Beri jeda 100ms agar hardware memproses perintah matinya mode auto.
        // Ini memastikan parameter 'absolute' terbuka dari status 'inactive'.
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        // LANGKAH 2: Setelah tidak terkunci, baru atur nilai absolutnya
        std::string cmd_set_val = "v4l2-ctl -d " + device_path +
                                  " -c focus_absolute=370" +
                                  " -c exposure_time_absolute=166" +
                                  " -c brightness=0";
        int ret = system(cmd_set_val.c_str());

        if (ret == 0)
        {
            RCLCPP_INFO(get_logger(), "[CAM%d] Parameter v4l2-ctl (Tecgear) berhasil di-lock", idx + 1);
        }
        else
        {
            RCLCPP_WARN(get_logger(), "[CAM%d] Gagal mengatur nilai absolut Tecgear", idx + 1);
        }
    }
    // Jika ini adalah kamera lain (misal device_id == 2)
    else if (config.device_id == 2)
    {
        RCLCPP_INFO(get_logger(), "[CAM%d] Melewati setting khusus Tecgear untuk %s", idx + 1, device_path.c_str());
    }
    // =========================================================

    RCLCPP_INFO(get_logger(),
                "[CAM%d] /dev/video%d opened | actual=%dx%d | fourcc=%s | "
                "mjpeg_passthrough=%s | topic=%s",
                idx + 1, config.device_id, actual_w, actual_h, fourcc_str.c_str(),
                state.mjpeg_passthrough_active ? "YES (hemat CPU)" : "no (software encode)",
                config.topic.c_str());

    return true;
}

// ============================================================
//  INIT: Publishers
// ============================================================

void RovVision::initPublishers()
{
    for (int i = 0; i < 2; ++i)
    {
        pub_cam_[i] = this->create_publisher<sensor_msgs::msg::CompressedImage>(
            cam_config_[i].topic, qos_cam_);

        RCLCPP_INFO(get_logger(), "[PUB] %s", cam_config_[i].topic.c_str());
    }
}

// ============================================================
//  INIT: Timers
// ============================================================

void RovVision::initTimers()
{
    timer_publish_ = this->create_wall_timer(
        std::chrono::microseconds(PUBLISH_US),
        std::bind(&RovVision::onPublish, this));

    timer_stats_ = this->create_wall_timer(
        5s,
        std::bind(&RovVision::onStatsLog, this));

    RCLCPP_INFO(get_logger(),
                "[TIMER] Publish=%ld us (%d fps target)",
                static_cast<long>(PUBLISH_US), CAM_FPS);
}

// ============================================================
//  INIT: Capture threads — satu thread per kamera, jalan bebas dari timer
// ============================================================

void RovVision::startCaptureThreads()
{
    running_ = true;
    for (int i = 0; i < 2; ++i)
    {
        capture_threads_[i] = std::thread(&RovVision::captureLoop, this, i);
    }
}

// ============================================================
//  CAPTURE THREAD LOOP
//  Tugasnya cuma: grab/retrieve, (kalau perlu) encode, taruh di slot.
//  Rate-nya mengikuti kecepatan kamera sendiri, TIDAK menunggu timer publish.
//  Jadi kamera lambat/hang tidak pernah memblokir kamera lain / node ROS.
// ============================================================

void RovVision::captureLoop(int idx)
{
    auto &state = *cam_state_[idx];
    auto &config = cam_config_[idx];

    while (running_.load())
    {
        if (!state.opened.load())
        {
            auto now = std::chrono::steady_clock::now();
            double dt = std::chrono::duration<double>(now - state.last_retry).count();

            if (dt < 2.0)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                continue; // retry maksimal setiap 2 detik
            }

            state.last_retry = now;
            if (!openCamera(idx))
            {
                RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 5000,
                                     "[CAM%d] Device tidak tersedia, retry 2s...", idx + 1);
                continue;
            }
        }

        sensor_msgs::msg::CompressedImage::UniquePtr msg;
        if (!captureAndPackage(idx, msg))
        {
            state.drop_count++;
            RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
                                 "[CAM%d] Frame drop! total=%lu",
                                 idx + 1,
                                 static_cast<unsigned long>(state.drop_count.load()));
            continue;
        }

        // Taruh di slot "terbaru" — overwrite kalau consumer belum sempat ambil,
        // karena kita cuma peduli frame paling baru (drop yang lama, sesuai QoS).
        {
            std::lock_guard<std::mutex> lock(state.slot_mutex);
            state.latest_msg = std::move(msg);
            state.has_new_frame = true;
        }

        state.frame_count++;
        state.fps_count++;

        auto now = std::chrono::steady_clock::now();
        double dt = std::chrono::duration<double>(now - state.fps_last_time).count();
        if (dt >= 1.0)
        {
            state.fps = state.fps_count / dt;
            state.fps_count = 0;
            state.fps_last_time = now;
        }
        state.last_frame = now;

        (void)config; // config dipakai di openCamera; di sini hanya utk kejelasan scope
    }
}

// ============================================================
//  CAPTURE + PACKAGE: grab satu frame lalu siapkan CompressedImage siap-publish
//
//  Jalur A (mjpeg_passthrough_active): retrieve() balikin buffer JPEG mentah
//    langsung dari hardware (CAP_PROP_CONVERT_RGB=0 sudah di-set) → tinggal
//    copy bytes-nya ke msg->data. TIDAK ADA decode, TIDAK ADA imencode.
//    Ini yang paling murah CPU-nya dan biasanya kunci utama buat capai 15fps
//    stabil di single-board computer.
//
//  Jalur B (software fallback): retrieve() balikin cv::Mat BGR biasa →
//    processFrame() (kalau ada overlay/inference) → cv::imencode ke JPEG.
// ============================================================

bool RovVision::captureAndPackage(int idx, sensor_msgs::msg::CompressedImage::UniquePtr &out)
{
    auto &state = *cam_state_[idx];
    auto &config = cam_config_[idx];

    if (!state.cap.isOpened())
        return false;

    // grab() + retrieve() lebih cepat dari read() karena decode terpisah
    if (!state.cap.grab())
    {
        RCLCPP_WARN(get_logger(),
                    "[CAM%d] grab() gagal — mencoba reconnect...", idx + 1);
        state.opened = false;
        return false;
    }

    out = std::make_unique<sensor_msgs::msg::CompressedImage>();
    out->header.stamp = this->now();
    out->header.frame_id = config.frame_id;
    out->format = "jpeg";

    if (state.mjpeg_passthrough_active)
    {
        cv::Mat raw; // 1D buffer of encoded bytes when CONVERT_RGB=0
        if (!state.cap.retrieve(raw) || raw.empty())
            return false;

        out->data.assign(raw.datastart, raw.dataend);
        return true;
    }

    cv::Mat frame;
    if (!state.cap.retrieve(frame) || frame.empty())
        return false;

    processFrame(idx, frame);

    std::vector<uint8_t> jpeg_buf;
    if (!cv::imencode(".jpg", frame, jpeg_buf, jpeg_params_))
    {
        RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
                             "[CAM%d] JPEG encode gagal!", idx + 1);
        return false;
    }

    out->data = std::move(jpeg_buf);
    return true;
}

// ============================================================
//  PLACEHOLDER: Proses frame sebelum dikirim (hanya jalur software encode)
// ============================================================

void RovVision::processFrame(int cam_idx, cv::Mat &frame)
{
    // CAM1 (idx 0) dipasang terbalik secara fisik → mirror horizontal.
    // flipCode = 0 → vertikal (atas-bawah), 1 → horizontal (mirror), -1 → keduanya.
    if (cam_idx == 1)
    {
        cv::flip(frame, frame, 1);
    }

    // === TODO: Tambahkan pemrosesan vision lain di sini ===
    //
    // Contoh overlay informasi:
    // std::string label = "CAM" + std::to_string(cam_idx + 1);
    // cv::putText(frame, label, {10, 30},
    //     cv::FONT_HERSHEY_SIMPLEX, 1.0, {0, 255, 0}, 2);
    //
    // Contoh object detection (YOLO):
    // auto results = yolo_.detect(frame);
    // for (auto &r : results) cv::rectangle(frame, r.bbox, {0,255,0}, 2);
    //
    // Catatan: kalau kamera pakai jalur MJPEG passthrough, fungsi ini TIDAK
    // pernah dipanggil (tidak ada decode ke cv::Mat). Set
    // try_mjpeg_passthrough = false di cam_config_ kalau butuh processFrame().

    // CV_UNUSED(cam_idx);
}

// ============================================================
//  TIMER: Publish @15fps — HANYA ambil slot terbaru dan publish.
//  Tidak ada I/O kamera, tidak ada encode di sini → callback ini super
//  ringan dan cepat, jadi timer tidak akan pernah "menumpuk" / telat.
// ============================================================

void RovVision::onPublish()
{
    for (int i = 0; i < 2; ++i)
    {
        if (cam_config_[i].device_id < 0)
            continue;

        auto &state = *cam_state_[i];
        sensor_msgs::msg::CompressedImage::UniquePtr msg;

        {
            std::lock_guard<std::mutex> lock(state.slot_mutex);
            if (!state.has_new_frame)
                continue; // belum ada frame baru sejak publish terakhir, skip
            msg = std::move(state.latest_msg);
            state.has_new_frame = false;
        }

        pub_cam_[i]->publish(std::move(msg));
    }
}

// ============================================================
//  TIMER: Log statistik
// ============================================================

void RovVision::onStatsLog()
{
    for (int i = 0; i < 2; ++i)
    {
        auto &state = *cam_state_[i];
        uint64_t frames = state.frame_count.load();
        uint64_t drops = state.drop_count.load();

        RCLCPP_INFO(get_logger(),
                    "[CAM%d] %s | frames=%lu | dropped=%lu | drop_rate=%.1f%% | "
                    "capture_FPS=%.1f | mode=%s",
                    i + 1,
                    state.opened.load() ? "OK" : "DISCONNECTED",
                    static_cast<unsigned long>(frames),
                    static_cast<unsigned long>(drops),
                    frames > 0 ? 100.0 * drops / (frames + drops) : 0.0,
                    state.fps,
                    state.mjpeg_passthrough_active ? "MJPEG-passthrough" : "software-encode");
    }
}