#include "intelligent.hpp"
// #include "broker.hpp"

#include <rclcpp/rclcpp.hpp>
#include <csignal>
#include <memory>
#include <iostream>

// ============================================================
//  Global untuk signal handler
// ============================================================

static rclcpp::executors::MultiThreadedExecutor *g_executor = nullptr;

static void signalHandler(int signum)
{
    std::cout << "\n[ROV] Signal " << signum
              << " diterima. Shutdown..." << std::endl;

    if (g_executor)
        g_executor->cancel();

    if (rclcpp::ok())
        rclcpp::shutdown();
}

// ============================================================
//  Main
// ============================================================

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);

    std::signal(SIGINT, signalHandler);
    std::signal(SIGTERM, signalHandler);

    // Baca rov_id dari ROS2 parameter yang di-pass launch file
    // Prioritas: rov_id:=X (launch arg) > export ROV_ID=X (env) > default 1
    auto param_node = std::make_shared<rclcpp::Node>("rov_param_reader");
    param_node->declare_parameter<int>("rov_id", ROV_ID);
    int rov_id = param_node->get_parameter("rov_id").as_int();

    if (rov_id < 1 || rov_id > 4)
    {
        std::cerr << "[ROV] rov_id tidak valid: " << rov_id
                  << " — fallback ke default=" << ROV_ID << std::endl;
        rov_id = ROV_ID;
    }

    std::cout << "[ROV] Starting ROV Node ID=" << rov_id << std::endl;

    // --- Buat node ---
    auto rov_node = std::make_shared<RovIntelligent>(rov_id);
    // auto broker_node = std::make_shared<BrokerNode>(rov_node);

    rclcpp::executors::MultiThreadedExecutor executor(
        rclcpp::ExecutorOptions(), 2);

    g_executor = &executor;

    executor.add_node(rov_node);
    // executor.add_node(broker_node);

    std::cout << "[ROV] Executor running. Ctrl+C untuk berhenti." << std::endl;

    try
    {
        executor.spin(); ///////////////////////////////////// MAIN LOOP ////////////////////////////////////
    }
    catch (const std::exception &e)
    {
        std::cerr << "[ROV] Exception: " << e.what() << std::endl;
    }

    // executor.remove_node(broker_node);
    executor.remove_node(rov_node);

    g_executor = nullptr;
    rclcpp::shutdown();

    std::cout << "[ROV] Shutdown selesai." << std::endl;
    return 0;
}
