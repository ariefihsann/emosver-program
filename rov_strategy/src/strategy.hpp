#pragma once
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/int32_multi_array.hpp>


// Global ROS node
extern rclcpp::Node::SharedPtr g_node;
extern rclcpp::Subscription<std_msgs::msg::Int32MultiArray>::SharedPtr embedded_sub;
extern uint16_t us1, us2;
extern uint8_t button;
extern uint8_t step_main;
extern double qx, qy, qz, qw;
extern double gyro_x, gyro_y, gyro_z;
extern double accel_x, accel_y, accel_z;
extern double heading_deg;
extern double depth;
extern double accurate_lat, accurate_lon;
extern double lat_target1, lon_target1;
extern double lat_target2, lon_target2;
extern uint32_t accurate_h_acc;
extern uint8_t accurate_satellites;
extern uint8_t accurate_fix_type;
extern bool accurate_position_valid;
extern double rs_pos_x, rs_pos_y, rs_pos_z;
extern double target_distance_relative, target_deg_relative;
extern double target1_lat, target1_lon, target1_lat_offset, target1_lon_offset, target2_lat, target2_lon;

// Initialize strategy
void strategy_init();
void strategy_loop();
void wait_sec(float sec, int step_main);
bool arm_pix1();
bool disarm_pix1();
bool set_pix1_mode(const std::string &mode);
bool manual_pix1();
bool stabilize_pix1();
bool depth_hold_pix1();
void rov_target_depth(float target_depth, int step);
void set_rc_channels(
    uint16_t ch1,
    uint16_t ch2,
    uint16_t ch3,
    uint16_t ch4,
    uint16_t ch5,
    uint16_t ch6,
    uint16_t ch7,
    uint16_t ch8);
double heading_pid(
    double target_heading_deg,
    double current_heading_deg);
void rov_heading(float target_heading_deg, int step);
void rov_move(int vx, int vy, int vz, int pitch, int roll, int yaw);
void spin_once(int step);
static double angle_diff_deg(double to, double from);
void startegy_test1();
void startegy_test2();
void startegy_main();
void startegy_movement();
void startegy_emergency_test();
void startegy_main_autonomous();
void startegy_main_autonomous_2();
void startegy_main_autonomous_3();
void startegy_main_autonomous_test();
void test1();
void test2();
void test3();
void get_position_accurate();
void quaternionToEuler(double x, double y, double z, double w, float &roll, float &pitch, float &yaw);
// void hard_reset_realsense()
void get_distance_deg1(double lat1, double lon1, double lat2, double lon2);
void get_lat_lon_offset(double lat1, double lon1, double lat2, double lon2);
