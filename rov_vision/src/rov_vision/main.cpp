/**
 * @file main.cpp
 * @brief Entry point Vision Node
 */

#include "rov_vision.hpp"
#include <rclcpp/rclcpp.hpp>
#include <csignal>
#include <memory>
#include <iostream>

static rclcpp::executors::SingleThreadedExecutor* g_executor = nullptr;

static void signalHandler(int signum)
{
    std::cout << "\n[VISION] Signal " << signum << " — shutdown..." << std::endl;
    if (g_executor) g_executor->cancel();
    if (rclcpp::ok()) rclcpp::shutdown();
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    std::signal(SIGINT,  signalHandler);
    std::signal(SIGTERM, signalHandler);

    // Baca rov_id dari parameter (di-pass oleh launch file)
    auto param_node = std::make_shared<rclcpp::Node>("vision_param_reader");
    param_node->declare_parameter<int>("rov_id", 1);
    int rov_id = param_node->get_parameter("rov_id").as_int();

    std::cout << "[VISION] Starting Vision Node ROV-" << rov_id << std::endl;

    auto cam_publisher = std::make_shared<RovVision>(rov_id);

    // SingleThreadedExecutor — capture + publish berjalan sekuensial
    // tidak perlu multi-thread karena bottleneck ada di camera capture
    rclcpp::executors::SingleThreadedExecutor executor;
    g_executor = &executor;
    executor.add_node(cam_publisher);

    std::cout << "[VISION] Running. Ctrl+C untuk berhenti." << std::endl;

    try { executor.spin(); }
    catch (const std::exception &e)
    { std::cerr << "[VISION] Exception: " << e.what() << std::endl; }

    executor.remove_node(cam_publisher);
    g_executor = nullptr;
    rclcpp::shutdown();

    std::cout << "[VISION] Shutdown selesai." << std::endl;
    return 0;
}
