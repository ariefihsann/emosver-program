#pragma once

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/int32_multi_array.hpp>

#include <thread>
#include <string>

struct EmbeddedData
{
    int us1 = 0;
    int us2 = 0;
    int button = 0;
};

class EmbeddedNode : public rclcpp::Node
{
public:
    EmbeddedNode();
    ~EmbeddedNode();

private:
    void serialLoop();
    bool parseCSV(const std::string &line);

    int serial_fd_;

    std::thread serial_thread_;

    EmbeddedData data_;

    rclcpp::Publisher<std_msgs::msg::Int32MultiArray>::SharedPtr publisher_;
};