#include "embedded.hpp"

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<EmbeddedNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}