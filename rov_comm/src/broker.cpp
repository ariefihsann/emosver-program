#include "broker.hpp"

// ============================================================
//  CONSTRUCTOR
// ============================================================

BrokerNode::BrokerNode(std::shared_ptr<RovNode> rov_node)
    : Node("broker_node")
    , rov_node_(std::move(rov_node))
{
    RCLCPP_INFO(get_logger(), "=== Broker Node Starting ===");

    initQoS();
    initSubscriptions();
    initTimer();

    RCLCPP_INFO(get_logger(),
        "=== Broker Ready | Forward=%d ms | EmbTimeout=%.0f s | VisionTimeout=%.0f s ===",
        BROKER_FORWARD_MS, EMBEDDED_TIMEOUT_SEC, VISION_TIMEOUT_SEC);
}

// ============================================================
//  INIT: QoS Internal
// ============================================================

void BrokerNode::initQoS()
{
    // Komunikasi internal ROV: BEST_EFFORT, depth 1, tidak perlu deadline ketat
    qos_internal_ = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_internal_.best_effort();
    qos_internal_.durability_volatile();
}

// ============================================================
//  INIT: Subscriptions dari node internal ROV
// ============================================================

void BrokerNode::initSubscriptions()
{
    // --- Subscriber: data dari EmbeddedNode ---
    sub_embedded_ = this->create_subscription<rov_comm::msg::EmbeddedData>(
        "/rov/internal/embedded",
        qos_internal_,
        std::bind(&BrokerNode::callbackEmbedded, this, std::placeholders::_1));

    RCLCPP_INFO(get_logger(), "[SUB] /rov/internal/embedded");

    // --- Subscriber: data dari VisionNode ---
    sub_vision_ = this->create_subscription<rov_comm::msg::VisionData>(
        "/rov/internal/vision",
        qos_internal_,
        std::bind(&BrokerNode::callbackVision, this, std::placeholders::_1));

    RCLCPP_INFO(get_logger(), "[SUB] /rov/internal/vision");
}

// ============================================================
//  INIT: Timer forward data ke RovNode
// ============================================================

void BrokerNode::initTimer()
{
    timer_forward_ = this->create_wall_timer(
        std::chrono::milliseconds(BROKER_FORWARD_MS),
        std::bind(&BrokerNode::onForwardData, this));
}

// ============================================================
//  CALLBACK: Data dari EmbeddedNode
// ============================================================

void BrokerNode::callbackEmbedded(const rov_comm::msg::EmbeddedData::SharedPtr msg)
{
    auto now = std::chrono::steady_clock::now();

    std::lock_guard<std::mutex> lock(broker_mutex_);

    cached_embedded_.pos_x       = msg->pos_x;
    cached_embedded_.pos_y       = msg->pos_y;
    cached_embedded_.pos_z       = msg->pos_z;
    cached_embedded_.heading     = msg->heading;
    cached_embedded_.depth       = msg->depth;
    cached_embedded_.roll        = msg->roll;
    cached_embedded_.pitch       = msg->pitch;
    cached_embedded_.battery_v   = msg->battery_v;
    cached_embedded_.battery_pct = msg->battery_pct;
    cached_embedded_.arm_status  = msg->arm_status;

    cached_embedded_.last_update = now;
    cached_embedded_.valid       = true;

    last_embedded_rx_ = now;
    has_embedded_     = true;
}

// ============================================================
//  CALLBACK: Data dari VisionNode
// ============================================================

void BrokerNode::callbackVision(const rov_comm::msg::VisionData::SharedPtr msg)
{
    auto now = std::chrono::steady_clock::now();

    std::lock_guard<std::mutex> lock(broker_mutex_);

    cached_vision_.last_update = now;
    cached_vision_.valid       = true;

    last_vision_rx_ = now;
    has_vision_     = true;

    RCL_UNUSED(msg); // hapus setelah TODO di atas diimplementasi
}

// ============================================================
//  TIMER: Forward data ke RovNode
// ============================================================

void BrokerNode::onForwardData()
{
    EmbeddedSensorData emb_copy;
    VisionData         vis_copy;

    {
        std::lock_guard<std::mutex> lock(broker_mutex_);

        // Cek freshness data sebelum diteruskan
        if (has_embedded_)
        {
            if (!isEmbeddedFresh())
            {
                // Data embedded sudah stale — tandai tidak valid
                cached_embedded_.valid = false;
                RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
                    "[BROKER] EmbeddedData STALE (>%.0f s tanpa update)",
                    EMBEDDED_TIMEOUT_SEC);
            }
            emb_copy = cached_embedded_;
        }

        if (has_vision_)
        {
            if (!isVisionFresh())
            {
                cached_vision_.valid = false;
                RCLCPP_WARN_THROTTLE(get_logger(), *get_clock(), 3000,
                    "[BROKER] VisionData STALE (>%.0f s tanpa update)",
                    VISION_TIMEOUT_SEC);
            }
            vis_copy = cached_vision_;
        }
    }

    // Teruskan ke RovNode (di luar lock agar tidak deadlock)
    if (has_embedded_ && rov_node_)
        rov_node_->updateEmbeddedData(emb_copy);

    if (has_vision_ && rov_node_)
        rov_node_->updateVisionData(vis_copy);
}

// ============================================================
//  HELPERS: Cek freshness data
// ============================================================

bool BrokerNode::isEmbeddedFresh() const
{
    if (!has_embedded_) return false;
    double dt = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - last_embedded_rx_).count();
    return dt < EMBEDDED_TIMEOUT_SEC;
}

bool BrokerNode::isVisionFresh() const
{
    if (!has_vision_) return false;
    double dt = std::chrono::duration<double>(
        std::chrono::steady_clock::now() - last_vision_rx_).count();
    return dt < VISION_TIMEOUT_SEC;
}
