#include "embedded.hpp"

#include <fcntl.h>
#include <unistd.h>
#include <termios.h>

#include <sstream>

EmbeddedNode::EmbeddedNode()
: Node("embedded_node")
{
    publisher_ =
        create_publisher<std_msgs::msg::Int32MultiArray>(
            "/embedded/data", 10);

    serial_fd_ = open(
        "/dev/serial/by-id/usb-STMicroelectronics_STM32_Virtual_ComPort_36A237553135-if00",
        O_RDWR | O_NOCTTY);

    if (serial_fd_ < 0)
    {
        RCLCPP_FATAL(get_logger(), "Cannot open serial port.");
        rclcpp::shutdown();
        return;
    }

    struct termios tty {};

    tcgetattr(serial_fd_, &tty);

    cfsetispeed(&tty, B115200);
    cfsetospeed(&tty, B115200);

    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;

    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CRTSCTS;

    tty.c_lflag = 0;
    tty.c_iflag = 0;
    tty.c_oflag = 0;

    tcsetattr(serial_fd_, TCSANOW, &tty);

    serial_thread_ =
        std::thread(&EmbeddedNode::serialLoop, this);
}

EmbeddedNode::~EmbeddedNode()
{
    if(serial_thread_.joinable())
        serial_thread_.join();

    if(serial_fd_ >= 0)
        close(serial_fd_);
}

bool EmbeddedNode::parseCSV(const std::string &line)
{
    std::stringstream ss(line);

    std::string item;

    if(!std::getline(ss,item,','))
        return false;
    data_.us1 = std::stoi(item);

    if(!std::getline(ss,item,','))
        return false;
    data_.us2 = std::stoi(item);

    if(!std::getline(ss,item,','))
        return false;
    data_.button = std::stoi(item);

    return true;
}

void EmbeddedNode::serialLoop()
{
    std::string line;
    char c;
    while(rclcpp::ok())
    {
        int n = read(serial_fd_, &c, 1);
        if(n <= 0)
            continue;

        if(c == '\r')
            continue;

        if(c == '\n')
        {
            if(parseCSV(line))
            {
                RCLCPP_INFO(
                    get_logger(),
                    "us1: %d us2: %d button: %d",
                    data_.us1,
                    data_.us2,
                    data_.button);

                std_msgs::msg::Int32MultiArray msg;
                msg.data =
                {
                    data_.us1,
                    data_.us2,
                    data_.button
                };
                publisher_->publish(msg);
            }
            line.clear();
        }
        else
        {
            line += c;
        }
    }
}