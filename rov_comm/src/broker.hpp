/**
 * @file broker.hpp
 * @brief Broker Node — Agregator Data Internal ROV
 * @details BrokerNode bertugas mengumpulkan data dari dua sumber internal:
 *   1. EmbeddedNode → /rov/internal/embedded (IMU, depth, baterai, dll)
 *   2. VisionNode   → /rov/internal/vision   (deteksi objek, dll)
 *
 *   Data yang masuk disimpan, digabung, lalu diteruskan ke RovNode
 *   untuk di-publish sebagai telemetri ke basestation.
 *
 *   BrokerNode TIDAK publish ke luar (ke basestation) secara langsung —
 *   dia hanya agregator internal. RovNode yang publish ke basestation.
 *
 *   TOPOLOGI INTERNAL:
 *
 *   EmbeddedNode ──► /rov/internal/embedded ──► BrokerNode ──► RovNode::updateEmbeddedData()
 *   VisionNode   ──► /rov/internal/vision   ──► BrokerNode ──► RovNode::updateVisionData()
 *
 *   Kenapa pakai Broker dan tidak langsung ke RovNode?
 *   - Memisahkan concern: embedded dan vision bisa develop independen
 *   - Broker bisa lakukan validasi, filtering, atau fusi data sebelum diteruskan
 *   - Mudah tambah sumber data baru (sonar, GPS, dll) tanpa ubah RovNode
 */

#pragma once

#include <rclcpp/rclcpp.hpp>
#include "rov_comm.hpp"

// Messages internal
#include "rov_comm/msg/embedded_data.hpp"
#include "rov_comm/msg/vision_data.hpp"

#include <memory>
#include <mutex>
#include <chrono>

using namespace std::chrono_literals;

// ============================================================
//  KONSTANTA BROKER
// ============================================================

/// Timeout embedded data — jika tidak ada data masuk selama ini,
/// data dianggap stale dan tidak diteruskan ke RovNode
constexpr double EMBEDDED_TIMEOUT_SEC = 1.0;

/// Timeout vision data
constexpr double VISION_TIMEOUT_SEC = 2.0;

/// Frekuensi broker meneruskan data ke RovNode (ms)
/// Harus <= ROV_PUBLISH_MS agar RovNode selalu punya data terbaru
constexpr int BROKER_FORWARD_MS = 8;

// ============================================================
//  KELAS: BrokerNode
// ============================================================

class BrokerNode : public rclcpp::Node
{
public:
    /**
     * @param rov_node  Shared pointer ke RovNode.
     *                  Broker meneruskan data langsung via method call,
     *                  bukan lewat topic tambahan (lebih efisien, zero-copy).
     */
    explicit BrokerNode(std::shared_ptr<RovNode> rov_node);
    ~BrokerNode() = default;

private:
    // --- Referensi ke RovNode ---
    std::shared_ptr<RovNode> rov_node_;

    // --- QoS internal (antar node di ROV yang sama) ---
    // Pakai BEST_EFFORT karena lokal, latency minimal
    rclcpp::QoS qos_internal_{rclcpp::QoS(1)};

    // --- Subscribers internal ---
    rclcpp::Subscription<rov_comm::msg::EmbeddedData>::SharedPtr sub_embedded_;
    rclcpp::Subscription<rov_comm::msg::VisionData>::SharedPtr   sub_vision_;

    // --- Timer: forward data ke RovNode ---
    rclcpp::TimerBase::SharedPtr timer_forward_;

    // --- Data cache (dilindungi mutex) ---
    mutable std::mutex   broker_mutex_;
    EmbeddedSensorData   cached_embedded_{};
    VisionData           cached_vision_{};

    // --- Tracking freshness data ---
    std::chrono::steady_clock::time_point last_embedded_rx_{};
    std::chrono::steady_clock::time_point last_vision_rx_{};
    bool has_embedded_ = false;
    bool has_vision_   = false;

    // --- Private methods ---
    void initQoS();
    void initSubscriptions();
    void initTimer();

    // Callbacks dari node internal ROV
    void callbackEmbedded(const rov_comm::msg::EmbeddedData::SharedPtr msg);
    void callbackVision(const rov_comm::msg::VisionData::SharedPtr msg);

    // Timer: teruskan data ke RovNode
    void onForwardData();

    // Helpers
    bool isEmbeddedFresh() const;
    bool isVisionFresh() const;
};
