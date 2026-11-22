#include "strategy.hpp"
#include <iostream>
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int32_multi_array.hpp"
#include "std_msgs/msg/float64.hpp"
#include "sensor_msgs/msg/imu.hpp"
#include "sensor_msgs/msg/nav_sat_fix.hpp"
#include "mavros_msgs/srv/command_bool.hpp"
#include "mavros_msgs/srv/set_mode.hpp"
#include "mavros_msgs/msg/override_rc_in.hpp"
#include <mavros_msgs/msg/gpsraw.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <math.h>
#include <stdio.h>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <cstdlib>

#define EARTH_RADIUS_M 6371000.0
#define DEG2RAD(d) ((d) * M_PI / 180.0)
#define RAD2DEG(r) ((r) * 180.0 / M_PI)

rclcpp::Node::SharedPtr g_node;
rclcpp::Subscription<std_msgs::msg::Int32MultiArray>::SharedPtr embedded_sub;
rclcpp::Subscription<sensor_msgs::msg::Imu>::SharedPtr imu_sub;
rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr heading_sub;
rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr altitude_sub;
rclcpp::Publisher<mavros_msgs::msg::OverrideRCIn>::SharedPtr rc_pub;
rclcpp::Subscription<mavros_msgs::msg::GPSRAW>::SharedPtr gps_raw_sub;
rclcpp::Subscription<sensor_msgs::msg::NavSatFix>::SharedPtr global_position_sub;
rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr realsense_sub;
rclcpp::Time rs_last_update;

// RealSense (T265/D4xx) odometry, global position estimate
double rs_pos_x, rs_pos_y, rs_pos_z;
double rs_qx, rs_qy, rs_qz, rs_qw;
double rs_roll, rs_pitch, rs_yaw;
bool rs_valid = false;


uint16_t us1, us2;
uint8_t button;
double qx, qy, qz, qw;
double gyro_x, gyro_y, gyro_z;
double accel_x, accel_y, accel_z;
double heading_deg;
double depth;

int32_t gps_lat_raw, gps_lon_raw;
double gps_lat, gps_lon;
uint8_t gps_fix_type;
uint8_t gps_satellites_visible;
uint16_t gps_eph, gps_epv;
uint32_t gps_h_acc, gps_v_acc, gps_vel_acc;
bool gps_position_locked = false;

// fused EKF global position (GLOBAL_POSITION_INT)
double global_lat, global_lon, global_alt;
int8_t global_fix_status;
double global_pos_cov[9]; // 3x3 row-major position covariance

// consecutive-sample gating
int gps_good_sample_count = 0;
const int GPS_REQUIRED_CONSECUTIVE_SAMPLES = 20; // ~1-2s depending on rate
const uint32_t GPS_H_ACC_THRESHOLD_MM = 300;      // 30cm
const uint8_t GPS_MIN_SATELLITES = 6;
const uint8_t GPS_MIN_FIX_TYPE = 4;               // DGPS or better

double accurate_lat = 40.72304, accurate_lon = 029.82703;
uint32_t accurate_h_acc = UINT32_MAX;
uint8_t accurate_satellites = 0;
uint8_t accurate_fix_type = 0;
bool accurate_position_valid = false;

double target_distance_relative, target_deg_relative;
double target1_lat =  40.72325, target1_lon =  029.82720, target1_lat_offset, target1_lon_offset, target2_lat = 40.72305, target2_lon = 029.82729;

void strategy_init()
{
    g_node = std::make_shared<rclcpp::Node>("rov_strategy");
    RCLCPP_INFO(
        g_node->get_logger(),
        "Strategy initialized.");
    embedded_sub =
    g_node->create_subscription<std_msgs::msg::Int32MultiArray>(
        "/embedded/data",
        10,
        [](const std_msgs::msg::Int32MultiArray::SharedPtr msg)
        {
            us1 = msg->data[0];
            us2 = msg->data[1];
            button = msg->data[2];
            // printf("ALT CALLBACK embedded_sub: %f\n", msg->data[2]);
        });

    rc_pub =
    g_node->create_publisher<mavros_msgs::msg::OverrideRCIn>(
        "/rov1/pixhawk1/rc/override",
        10);

    imu_sub =
    g_node->create_subscription<sensor_msgs::msg::Imu>(
        "/rov1/pixhawk1/imu/data",
        rclcpp::SensorDataQoS(),
        [](const sensor_msgs::msg::Imu::SharedPtr msg)
        {
            // Orientation (quaternion)
            qx = msg->orientation.x;
            qy = msg->orientation.y;
            qz = msg->orientation.z;
            qw = msg->orientation.w;

            // Angular velocity (rad/s)
            gyro_x = msg->angular_velocity.x;
            gyro_y = msg->angular_velocity.y;
            gyro_z = msg->angular_velocity.z;

            // Linear acceleration (m/s²)
            accel_x = msg->linear_acceleration.x;
            accel_y = msg->linear_acceleration.y;
            accel_z = msg->linear_acceleration.z;
            // printf("ALT CALLBACK imu_sub: %f\n", msg->orientation.x);
        });

    heading_sub =
        g_node->create_subscription<std_msgs::msg::Float64>(
            "/rov1/pixhawk1/global_position/compass_hdg",
            rclcpp::SensorDataQoS(),
            [](const std_msgs::msg::Float64::SharedPtr msg)
            {   
                heading_deg = msg->data;
                // printf("ALT CALLBACK heading_sub: %f\n", msg->data);
                
            });

    altitude_sub =
        g_node->create_subscription<std_msgs::msg::Float64>(
            "/rov1/pixhawk1/global_position/rel_alt",
            rclcpp::SensorDataQoS(),
            [](const std_msgs::msg::Float64::SharedPtr msg)
            {
                depth = -msg->data;
                // printf("ALT CALLBACK altitude_sub: %f\n", msg->data);
            });
    
    gps_raw_sub =
    g_node->create_subscription<mavros_msgs::msg::GPSRAW>(
        "/rov1/pixhawk1/gpsstatus/gps1/raw",
        rclcpp::SensorDataQoS(),
        [](const mavros_msgs::msg::GPSRAW::SharedPtr msg)
        {
            gps_lat_raw = msg->lat;
            gps_lon_raw = msg->lon;
            gps_lat = static_cast<double>(msg->lat) / 1e7;
            gps_lon = static_cast<double>(msg->lon) / 1e7;
            gps_fix_type = msg->fix_type;
            gps_satellites_visible = msg->satellites_visible;
            gps_eph = msg->eph;
            gps_epv = msg->epv;
            gps_h_acc = msg->h_acc;
            gps_v_acc = msg->v_acc;
            gps_vel_acc = msg->vel_acc;

            // gating: check if this sample meets the quality threshold
            bool sample_is_good =
                gps_fix_type >= GPS_MIN_FIX_TYPE &&
                gps_satellites_visible >= GPS_MIN_SATELLITES &&
                gps_h_acc < GPS_H_ACC_THRESHOLD_MM;

            if (sample_is_good)
            {
                gps_good_sample_count++;
            }
            else
            {
                gps_good_sample_count = 0;
            }

            if (!gps_position_locked &&
                gps_good_sample_count >= GPS_REQUIRED_CONSECUTIVE_SAMPLES)
            {
                gps_position_locked = true;
                RCLCPP_INFO(
                    g_node->get_logger(),
                    "GPS position locked: lat=%.7f lon=%.7f h_acc=%umm sats=%u",
                    gps_lat, gps_lon, gps_h_acc, gps_satellites_visible);
            }

            // printf("ALT CALLBACK gps_raw_sub: fix=%u sats=%u h_acc=%u\n",
            //     msg->fix_type, msg->satellites_visible, msg->h_acc);
        });

    // QoS sensor_data: BEST_EFFORT + VOLATILE
    rclcpp::QoS qos_rs = rclcpp::QoS(rclcpp::KeepLast(1));
    qos_rs.best_effort();
    qos_rs.durability_volatile();

    realsense_sub =
    g_node->create_subscription<nav_msgs::msg::Odometry>(
        "/camera/pose/sample",
        qos_rs,
        [](const nav_msgs::msg::Odometry::SharedPtr msg)
        {
            float roll, pitch, yaw;
            quaternionToEuler(
                msg->pose.pose.orientation.x,
                msg->pose.pose.orientation.y,
                msg->pose.pose.orientation.z,
                msg->pose.pose.orientation.w,
                roll, pitch, yaw);

            rs_pos_x = msg->pose.pose.position.x;
            rs_pos_y = msg->pose.pose.position.y;
            rs_pos_z = msg->pose.pose.position.z;

            rs_qx = msg->pose.pose.orientation.x;
            rs_qy = msg->pose.pose.orientation.y;
            rs_qz = msg->pose.pose.orientation.z;
            rs_qw = msg->pose.pose.orientation.w;

            rs_roll = roll;
            rs_pitch = pitch;
            rs_yaw = yaw;

            rs_valid = true;
            rs_last_update = g_node->now();

            // printf("ALT CALLBACK realsense_sub: x=%f y=%f z=%f\n",
            //     rs_pos_x, rs_pos_y, rs_pos_z);
        });

    RCLCPP_INFO(g_node->get_logger(), "[SUB] /camera/pose/sample (Realsense T265)");

    global_position_sub =
    g_node->create_subscription<sensor_msgs::msg::NavSatFix>(
        "/rov1/pixhawk1/global_position/global",
        rclcpp::SensorDataQoS(),
        [](const sensor_msgs::msg::NavSatFix::SharedPtr msg)
        {
            global_lat = msg->latitude;
            global_lon = msg->longitude;
            global_alt = msg->altitude;
            global_fix_status = msg->status.status;

            for (int i = 0; i < 9; i++)
            {
                global_pos_cov[i] = msg->position_covariance[i];
            }

            // printf("ALT CALLBACK global_position_sub: lat=%f lon=%f\n",
            //     msg->latitude, msg->longitude);
        });
}


void strategy_loop()
{
    static int counter = 0;
    counter++;
    RCLCPP_INFO_THROTTLE(
        g_node->get_logger(),
        *g_node->get_clock(),
        1000,
        "Loop count = %d",
        counter);
    // printf("test");
}

// void hard_reset_realsense()
// {
//     RCLCPP_WARN(g_node->get_logger(), "Hard-restarting RealSense node...");
//     rs_valid = false; // mark stale until fresh data arrives
//     int ret = std::system("pkill -f realsense2_camera_node");
//     if (ret != 0) {
//         RCLCPP_WARN(g_node->get_logger(), "pkill returned nonzero (%d) — process may not have been running", ret);
//     }
//     // respawn=True in launch will bring it back up; wait for rs_valid to go true again
//     // before resuming position_pid_update()
// }

void quaternionToEuler(double x, double y, double z, double w,
                        float &roll, float &pitch, float &yaw)
{
    // roll (x-axis rotation)
    double sinr_cosp = 2 * (w * x + y * z);
    double cosr_cosp = 1 - 2 * (x * x + y * y);
    roll = static_cast<float>(std::atan2(sinr_cosp, cosr_cosp));

    // pitch (y-axis rotation)
    double sinp = 2 * (w * y - z * x);
    if (std::abs(sinp) >= 1)
        pitch = static_cast<float>(std::copysign(M_PI / 2, sinp)); // clamp at poles
    else
        pitch = static_cast<float>(std::asin(sinp));

    // yaw (z-axis rotation)
    double siny_cosp = 2 * (w * z + x * y);
    double cosy_cosp = 1 - 2 * (y * y + z * z);
    yaw = static_cast<float>(std::atan2(siny_cosp, cosy_cosp));
}

// void wait_sec(float sec, int step) {
//     static rclcpp::Clock clock(RCL_STEADY_TIME);
//     static rclcpp::Time start;
//     static int in_step = 1;

//     if(in_step == 1) {
//         in_step = 2;
//         start = clock.now();
//     }
//     if(((clock.now()) - start).seconds() >=  sec) {
//         in_step = 1;
//         step_main = step;
//     }
// }

void wait_sec(float sec, int next_step) {
    static rclcpp::Clock clock(RCL_STEADY_TIME);
    static rclcpp::Time start;
    static int active_step = -1; // Tracks which step we are currently timing

    // If we are calling this from a new step, reset the clock!
    if(active_step != step_main) {
        active_step = step_main;
        start = clock.now();
    }

    // Check if the time has elapsed
    if(((clock.now()) - start).seconds() >= sec) {
        active_step = -1;      // Reset tracking for safety
        step_main = next_step; // Move to the next step
    }
}

void rov_target_depth(float target_depth, int step){
    set_rc_channels(
        1500, // CH1 untouched
        1500, // CH2 untouched
        1300,  // CH3 vertical
        1500,
        1500,
        1500,
        1500,
        1500
    );
    if(depth >= (target_depth-0.02) && depth <= (target_depth+0.02)) {
        set_rc_channels(
            1500, // CH1 untouched
            1500, // CH2 untouched
            1500,  // CH3 vertical
            1500,
            1500,
            1500,
            1500,
            1500
        );
        step_main = step;
    }
}

// double heading_pid(
//     double target_heading_deg,
//     double current_heading_deg)
// {
//     static double integral = 0.0;
//     static double previous_error = 0.0;

//     // PID parameters (tune these)
//     const double Kp = 1.5;
//     const double Ki = 0.07;
//     const double Kd = 0.002;

//     const double dt = 0.02; // 50Hz

//     // Calculate shortest angle error (-180 to +180)
//     double error = target_heading_deg - current_heading_deg;

//     if (error > 180.0)
//         error -= 360.0;
//     else if (error < -180.0)
//         error += 360.0;

//     // PID
//     integral += error * dt;
//     if(integral >= 100) {
//         integral = 100;
//     }

//     double derivative =
//         (error - previous_error) / dt;

//     previous_error = error;

//     double output =
//         (Kp * error) +
//         (Ki * integral) +
//         (Kd * derivative);

//     // Limit PID output
//     if (output > 400)
//         output = 400;
//     if (output < -400)
//         output = -400;

//     return output;
// }

// void rov_heading(float target_heading_deg, int step)
// {
//     double pid_output =
//         heading_pid(
//             target_heading_deg,
//             heading_deg);

//     // Reverse direction if needed
//     double direction = 1.0;
//     // direction = -1.0;  // uncomment if yaw direction is reversed

//     int yaw_pwm =
//         1500 + (direction * pid_output);

//     // Limit RC range
//     if (yaw_pwm > 1600)
//         yaw_pwm = 1600;

//     if (yaw_pwm < 1400)
//         yaw_pwm = 1400;


//     set_rc_channels(
//         1500, // RC1 pitch
//         1500, // RC2 roll
//         1500, // RC3 depth hold
//         yaw_pwm, // RC4 yaw
//         1500, // RC5 forward
//         1500, // RC6 lateral
//         1500, // RC7
//         1500  // RC8
//     );
//     printf("yaw_pwm: %d", yaw_pwm);


//     // Optional: finish step when heading is reached
//     if (fabs(target_heading_deg - heading_deg) <= 2.0)
//     {
//         step_main = step;
//     }
// }

void get_distance_deg1(double lat1, double lon1, double lat2, double lon2) {
    double dlat, dlon, a, c, distance, bearing;
    double lat1_r, lat2_r, lon1_r, lon2_r;
    double y, x;

    // Convert everything to radians first
    lat1_r = DEG2RAD(lat1);
    lat2_r = DEG2RAD(lat2);
    lon1_r = DEG2RAD(lon1);
    lon2_r = DEG2RAD(lon2);

    dlat = lat2_r - lat1_r;
    dlon = lon2_r - lon1_r;

    // Haversine distance
    a = sin(dlat / 2) * sin(dlat / 2) +
        cos(lat1_r) * cos(lat2_r) * sin(dlon / 2) * sin(dlon / 2);
    c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = EARTH_RADIUS_M * c;

    // Initial bearing
    y = sin(dlon) * cos(lat2_r);
    x = cos(lat1_r) * sin(lat2_r) - sin(lat1_r) * cos(lat2_r) * cos(dlon);
    bearing = RAD2DEG(atan2(y, x));
    bearing = fmod(bearing + 360.0, 360.0);

    target_distance_relative = distance;
    target_deg_relative = bearing;
}

void get_lat_lon_offset(double lat1, double lon1, double lat2, double lon2)
{
    constexpr double EARTH_RADIUS = 6371000.0; // meters
    constexpr double offset = 2.0;             // meters

    // Convert degrees -> radians
    double lat1_rad = lat1 * M_PI / 180.0;
    double lon1_rad = lon1 * M_PI / 180.0;
    double lat2_rad = lat2 * M_PI / 180.0;
    double lon2_rad = lon2 * M_PI / 180.0;

    // Bearing from start -> target
    double dlon = lon2_rad - lon1_rad;

    double bearing = atan2(
        sin(dlon) * cos(lat2_rad),
        cos(lat1_rad) * sin(lat2_rad) -
        sin(lat1_rad) * cos(lat2_rad) * cos(dlon)
    );

    // Move BACKWARD from target by `offset` meters
    double angular_distance = offset / EARTH_RADIUS;

    double lat = asin(
        sin(lat2_rad) * cos(angular_distance) -
        cos(lat2_rad) * sin(angular_distance) * cos(bearing)
    );

    double lon = lon2_rad - atan2(
        sin(bearing) * sin(angular_distance) * cos(lat2_rad),
        cos(angular_distance) -
        sin(lat2_rad) * sin(lat)
    );

    // Convert radians -> degrees
    target1_lat_offset = lat * 180.0 / M_PI;
    target1_lon_offset = lon * 180.0 / M_PI;
}

double heading_pid(
    double target_heading_deg,
    double current_heading_deg)
{
    static double integral = 0.0;
    static double previous_error = 0.0;

    // PID parameters (tune these)
    const double Kp = 1.7;
    const double Ki = 0.5;
    const double Kd = 0.001;

    const double dt = 0.02; // 50Hz

    // Calculate shortest angle error (-180 to +180)
    double error = target_heading_deg - current_heading_deg;

    if (error > 180.0)
        error -= 360.0;
    else if (error < -180.0)
        error += 360.0;

    // PID
    integral += error * dt;
    
    // FIX 1: Limit integral in BOTH directions to prevent negative windup
    if(integral >= 100) {
        integral = 100;
    } else if (integral <= -100) {
        integral = -100;
    }

    double derivative =
        (error - previous_error) / dt;

    previous_error = error;

    double output =
        (Kp * error) +
        (Ki * integral) +
        (Kd * derivative);

    // FIX 2: Limit PID output to 100 instead of 400. 
    // Since your PWM limits are 1400-1600, a max output of 100 prevents 
    // the PID from winding up past what the thrusters can physically do.
    if (output > 100)
        output = 100;
    if (output < -100)
        output = -100;

    return output;
}

void rov_heading(float target_heading_deg, int step)
{
    double pid_output =
        heading_pid(
            target_heading_deg,
            heading_deg); // Assuming heading_deg is a global

    // Reverse direction if needed
    double direction = 1.0;
    // direction = -1.0;  // uncomment if yaw direction is reversed

    int yaw_pwm =
        1500 + (direction * pid_output);

    // Limit RC range
    if (yaw_pwm > 1600)
        yaw_pwm = 1600;

    if (yaw_pwm < 1400)
        yaw_pwm = 1400;

    set_rc_channels(
        1500, // RC1 pitch
        1500, // RC2 roll
        1500, // RC3 depth hold
        yaw_pwm, // RC4 yaw
        1500, // RC5 forward
        1500, // RC6 lateral
        1500, // RC7
        1500  // RC8
    );
    printf("yaw_pwm: %d\n", yaw_pwm);

    // FIX 3: Calculate the shortest distance for the completion check 
    // to handle the 360-degree wrap-around safely.
    double finish_error = target_heading_deg - heading_deg;
    if (finish_error > 180.0) 
        finish_error -= 360.0;
    else if (finish_error < -180.0) 
        finish_error += 360.0;

    // Optional: finish step when heading is reached
    if (fabs(finish_error) <= 2.0)
    {
        step_main = step; // Assuming step_main is a global
    }
}
void rov_move(int vx, int vy, int vz, int pitch, int roll, int yaw) { //input +- 400
    if(vx == 0) vx = 1500;
    else vx = vx + 1500;

    if(vy == 0) vy = 1500;
    else vy = vy + 1500;

    if(vz == 0) vz = 1500;
    else vz = vz + 1500;

    if(pitch == 0) pitch = 1500;
    else pitch = pitch + 1500;

    if(roll == 0) roll = 1500;
    else roll = roll + 1500;

    if(yaw == 0) yaw = 1500;
    else yaw = yaw + 1500;

    set_rc_channels(
        pitch, // RC1 pitch
        roll, // RC2 roll
        vz, // RC3 depth hold
        yaw, // RC4 yaw
        vy, // RC5 forward
        vx, // RC6 lateral
        pitch, // RC7
        1500  // RC8
    );
}

static double angle_diff_deg(double to, double from)
{
    double diff = std::fmod(to - from + 180.0, 360.0);
    if (diff < 0)
        diff += 360.0;
    return diff - 180.0;
}

void spin_once(int start_step)
{
    static double heading_start;
    static int function_step = 1;

    switch (function_step)
    {
        case 1:
            heading_start = heading_deg;
            function_step = 2;
            break;

        case 2:
            // spin in place (pure yaw)
            rov_move(0, 0, 0, 0, 0, 100);

            // escape at least 45 deg from where we started
            if (std::fabs(angle_diff_deg(heading_deg, heading_start)) >= 45.0)
            {
                function_step = 3;
            }
            break;

        case 3:
            // keep spinning the same direction until we come back
            // around to within 5 deg of the start heading
            rov_move(0, 0, 0, 0, 0, 100);

            if (std::fabs(angle_diff_deg(heading_deg, heading_start)) <= 5.0)
            {
                function_step = 99;
            }
            break;

        case 99:
            // stop the vehicle
            set_rc_channels(
                1500, 1500, 1500, 1500,
                1500, 1500, 1500, 1500);

            step_main = start_step;
            function_step = 1; // reset for next time this is called
            break;
    }
}

void get_position_accurate()
{
    RCLCPP_INFO(g_node->get_logger(), "get_position_accurate: starting acquisition (max 10s)...");

    const auto timeout = std::chrono::seconds(10);
    const auto start_time = std::chrono::steady_clock::now();

    // Track the best sample seen during the window
    uint32_t best_h_acc = UINT32_MAX;
    uint8_t best_satellites = 0;
    uint8_t best_fix_type = 0;
    double best_lat = 0.0, best_lon = 0.0;
    bool found_valid_sample = false;

    while (rclcpp::ok())
    {
        // process incoming GPSRAW callbacks so gps_* globals are fresh
        rclcpp::spin_some(g_node);

        auto elapsed = std::chrono::steady_clock::now() - start_time;

        // only consider samples with at least a 3D fix
        if (gps_fix_type >= 3 && gps_satellites_visible > 0)
        {
            bool is_better =
                !found_valid_sample ||
                gps_satellites_visible > best_satellites ||
                (gps_satellites_visible == best_satellites && gps_h_acc < best_h_acc);

            if (is_better)
            {
                found_valid_sample = true;
                best_h_acc = gps_h_acc;
                best_satellites = gps_satellites_visible;
                best_fix_type = gps_fix_type;
                best_lat = gps_lat;
                best_lon = gps_lon;

                RCLCPP_INFO(
                    g_node->get_logger(),
                    "get_position_accurate: new best sample -> sats=%u fix=%u h_acc=%umm",
                    best_satellites, best_fix_type, best_h_acc);
            }

            // Early exit if we already have a great fix: strong satellite count
            // and tight accuracy, no need to keep waiting the full 10s
            if (best_satellites >= 12 && best_h_acc < GPS_H_ACC_THRESHOLD_MM)
            {
                RCLCPP_INFO(
                    g_node->get_logger(),
                    "get_position_accurate: excellent fix found early, stopping wait.");
                break;
            }
        }

        if (elapsed >= timeout)
        {
            RCLCPP_INFO(g_node->get_logger(), "get_position_accurate: timeout reached (10s).");
            break;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    if (found_valid_sample)
    {
        accurate_lat = best_lat;
        accurate_lon = best_lon;
        accurate_h_acc = best_h_acc;
        accurate_satellites = best_satellites;
        accurate_fix_type = best_fix_type;
        accurate_position_valid = true;

        RCLCPP_INFO(
            g_node->get_logger(),
            "get_position_accurate: DONE. lat=%.7f lon=%.7f h_acc=%umm sats=%u fix=%u",
            accurate_lat, accurate_lon, accurate_h_acc, accurate_satellites, accurate_fix_type);
    }
    else
    {
        accurate_position_valid = false;
        RCLCPP_WARN(
            g_node->get_logger(),
            "get_position_accurate: FAILED. No valid GPS sample acquired within 10s.");
    }
}
// void spin_once(int start_step){
//     static double heading_start;
//     static int function_step = 1;

//     switch(function_step) {
//         case 1:
//             heading_start = heading_deg +;
//             function_step = 2;
//             break;
        
//         case 1:
//             rov_move(0, 100, 0, 0, 0, 100);
//             //if escape +- 45 deg of heading_start, function_step = 3;
//             //note make suure it can handle the degree over 360

//             break;
        
//         case 1:
//             rov_move(0, 100, 0, 0, 0, 100);
//             //if inside within +- 5 deg of heading_start, function_step = 99;
//             break;

//         case 99:
//             step_main = step;
//             function_step = 1
//             break;
//     }
//     step_main = step;
// }

/////////////////////////////////////////////////////////////////////////////////////////////////

bool arm_pix1()
{
    auto arm_client =
        g_node->create_client<mavros_msgs::srv::CommandBool>(
            "/rov1/pixhawk1/cmd/arming");

    if (!arm_client->wait_for_service(std::chrono::seconds(3)))
    {
        RCLCPP_ERROR(
            g_node->get_logger(),
            "Arming service not available");
        return false;
    }

    auto request =
        std::make_shared<mavros_msgs::srv::CommandBool::Request>();

    request->value = true;   // true = arm, false = disarm

    auto future = arm_client->async_send_request(request);

    if (rclcpp::spin_until_future_complete(
            g_node,
            future) == rclcpp::FutureReturnCode::SUCCESS)
    {
        auto response = future.get();

        if (response->success)
        {
            RCLCPP_INFO(
                g_node->get_logger(),
                "Vehicle armed");
            return true;
        }
        else
        {
            RCLCPP_ERROR(
                g_node->get_logger(),
                "Arm failed");
        }
    }

    return false;
}

bool disarm_pix1()
{
    auto arm_client =
        g_node->create_client<mavros_msgs::srv::CommandBool>(
            "/rov1/pixhawk1/cmd/arming");

    if (!arm_client->wait_for_service(std::chrono::seconds(3)))
    {
        RCLCPP_ERROR(
            g_node->get_logger(),
            "Arming service not available");
        return false;
    }

    auto request =
        std::make_shared<mavros_msgs::srv::CommandBool::Request>();

    request->value = false;   // true = arm, false = disarm

    auto future = arm_client->async_send_request(request);

    if (rclcpp::spin_until_future_complete(
            g_node,
            future) == rclcpp::FutureReturnCode::SUCCESS)
    {
        auto response = future.get();

        if (response->success)
        {
            RCLCPP_INFO(
                g_node->get_logger(),
                "Vehicle disarmed");
            return true;
        }
        else
        {
            RCLCPP_ERROR(
                g_node->get_logger(),
                "Disarm failed");
        }
    }

    return false;
}

bool manual_pix1()
{
    return set_pix1_mode("MANUAL");
}

bool stabilize_pix1()
{
    return set_pix1_mode("STABILIZE");
}

bool depth_hold_pix1()
{
    return set_pix1_mode("ALT_HOLD");
}

bool set_pix1_mode(const std::string &mode) //input: STABILIZE, ALT_HOLD
{
    auto mode_client =
        g_node->create_client<mavros_msgs::srv::SetMode>(
            "/rov1/pixhawk1/set_mode");

    if (!mode_client->wait_for_service(std::chrono::seconds(3)))
    {
        RCLCPP_ERROR(
            g_node->get_logger(),
            "Set mode service not available");
        return false;
    }

    auto request =
        std::make_shared<mavros_msgs::srv::SetMode::Request>();

    request->custom_mode = mode;

    auto future = mode_client->async_send_request(request);

    if (rclcpp::spin_until_future_complete(
            g_node,
            future) == rclcpp::FutureReturnCode::SUCCESS)
    {
        auto response = future.get();

        if (response->mode_sent)
        {
            RCLCPP_INFO(
                g_node->get_logger(),
                "Mode changed to %s",
                mode.c_str());
            return true;
        }
        else
        {
            RCLCPP_ERROR(
                g_node->get_logger(),
                "Mode change failed");
        }
    }

    return false;
}

void set_rc_channels(
    uint16_t ch1,
    uint16_t ch2,
    uint16_t ch3,
    uint16_t ch4,
    uint16_t ch5,
    uint16_t ch6,
    uint16_t ch7,
    uint16_t ch8)
{
    mavros_msgs::msg::OverrideRCIn rc;

    // 65535 = don't override this channel
    for (auto &ch : rc.channels)
    {
        ch = 65535;
    }

    rc.channels[0] = ch1; // RC1 pitch
    rc.channels[1] = ch2; // RC2 roll
    rc.channels[2] = ch3; // RC3 Throttle / Vertical
    rc.channels[3] = ch4; // RC4 Yaw
    rc.channels[4] = ch5; // RC5 Forward
    rc.channels[5] = ch6; // RC6 Lateral (Strafe)
    rc.channels[6] = ch7; // RC7
    rc.channels[7] = ch8; // RC8
    // printf("CALLBACK_TEST\n");
    rc_pub->publish(rc);
}

///////////////////////////////////////////////////////////////////////////////

void startegy_test1() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2: Waiting 3 seconds.\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3: Going to target depth using Depth Hold (1 sec).\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        // rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4: Heading North and waiting 1 second.\n");
        // rov_heading(0.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        rov_move(0, 0, 0, 0, 0, 0);
        
        step_main = 5;
        break;

    case 5:
        printf("Step 5: Moving forward with North heading lock for 15 seconds.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        rov_move(100, 0, 0, 0, 0, 0);
        wait_sec(5.0, 3);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6: Stop and wait 2 seconds.\n");
        rov_move(0, 0, 0, 0, 0, 0);
        step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7: Heading East and waiting 1 second.\n");
        step_main = 8;
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(3.0, 8);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8: Moving forward with East heading lock for 15 seconds.\n");
        step_main = 9;
        break;

    case 9:
        printf("Step 9: Stop and wait 2 seconds.\n");
        step_main = 10;
        break;

    case 10:
        printf("Step 10: Heading North and waiting 1 second.\n");
        step_main = 11;
        break;

    case 11:
        printf("Step 11: Perform one full circle (1 m diameter).\n");
        step_main = 12;
        break;

    case 12:
        printf("Step 12: Perform one 3/4 circle (1 m diameter).\n");
        step_main = 13;
        break;

    case 13:
        printf("Step 13: Stop and wait 2 seconds.\n");
        step_main = 14;
        break;

    case 14:
        printf("Step 14: Heading South and waiting 1 second.\n");
        step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void startegy_test2() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2: Waiting 3 seconds.\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3: Going to target depth using Depth Hold (1 sec).\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4: Heading North and waiting 1 second.\n");
        rov_heading(0.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5: Moving forward with North heading lock for 15 seconds.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 22);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6: Stop and wait 2 seconds.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(90.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7: Heading East and waiting 1 second.\n");
        step_main = 8;
        rov_move(0, 70, 0, 0, 0, 0);
        wait_sec(5.0, 8);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8: Moving forward with East heading lock for 15 seconds.\n");
        // step_main = 9;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9: Stop and wait 2 seconds.\n");
        step_main = 10;
        stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10: Heading North and waiting 1 second.\n");
        step_main = 11;
        break;

    case 11:
        printf("Step 11: Perform one full circle (1 m diameter).\n");
        step_main = 12;
        break;

    case 12:
        printf("Step 12: Perform one 3/4 circle (1 m diameter).\n");
        step_main = 13;
        break;

    case 13:
        printf("Step 13: Stop and wait 2 seconds.\n");
        step_main = 14;
        break;

    case 14:
        printf("Step 14: Heading South and waiting 1 second.\n");
        step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void startegy_main() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(92.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 8);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void startegy_movement() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(182.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 22);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 90, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}


void startegy_emergency_test() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && manual_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        // rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(10.0, 22);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(182.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 22);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 90, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        disarm_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void test1() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && manual_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        // rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(182.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 22);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 90, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void test2() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && manual_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        // rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        rov_move(100, 0, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(182.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 22);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 90, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void test3() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && manual_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        // rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        rov_heading(2.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 6);

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(182.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 22);
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        // step_main = 9;
        rov_heading(2.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 70, 0, 0, 0, 50);
        wait_sec(29.0, 10);
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 90, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void startegy_main_autonomous() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        get_distance_deg1(accurate_lat, accurate_lon, target1_lat, target1_lon);
        rov_heading((target_deg_relative-6.0)+ 33.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative - 2)/0.35, 6);/////calibarte the 1.0(speed m/s)

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(-90.0 + (target_deg_relative-6.0)+ 33.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 150, 0, 0, 0, 50); ////////////calibrate the speed, make sure it spin 4 meters diameter
        wait_sec(29.0, 8); ////////////////////////calibrate the timing, makesure it spin once
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        get_lat_lon_offset(accurate_lat, accurate_lon, target1_lat, target1_lon);
        get_distance_deg1(target1_lat_offset, target1_lon_offset, target2_lat, target2_lon);
        // step_main = 9;
        rov_heading((target_deg_relative-6.0)+ 33.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative)/0.35, 14); /////calibarte the 1.0(speed m/s)////////////////////end
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}


void startegy_main_autonomous_2() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1() ) //& depth_hold_pix1()  
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);

        rov_target_depth(0.2, 4);

        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        get_distance_deg1(accurate_lat, accurate_lon, target1_lat, target1_lon);
        rov_heading(18.7 + 33.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(53.0, 6);/////calibarte the 1.0(speed m/s)

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(-90.0 + 18.7 + 33.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 150, 0, 0, 0, 50); ////////////calibrate the speed, make sure it spin 4 meters diameter
        wait_sec(29.0, 8); ////////////////////////calibrate the timing, makesure it spin once
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        get_lat_lon_offset(accurate_lat, accurate_lon, target1_lat, target1_lon);
        get_distance_deg1(target1_lat_offset, target1_lon_offset, target2_lat, target2_lon);
        // step_main = 9;
        rov_heading(145.0 + 33.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(25.0, 14); /////calibarte the 1.0(speed m/s)////////////////////end
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}

void startegy_main_autonomous_3() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        accurate_lat = 40.72304;
        accurate_lon = 029.82703;
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        get_distance_deg1(accurate_lat, accurate_lon, target1_lat, target1_lon);
        rov_heading((target_deg_relative-6.0)+ 33.0, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative - 2)/0.5, 6);/////calibarte the 1.0(speed m/s)

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(-90.0 + (target_deg_relative-6.0)+ 33.0, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 150, 0, 0, 0, 50); ////////////calibrate the speed, make sure it spin 4 meters diameter
        wait_sec(29.0, 8); ////////////////////////calibrate the timing, makesure it spin once
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        get_lat_lon_offset(accurate_lat, accurate_lon, target1_lat, target1_lon);
        get_distance_deg1(target1_lat_offset, target1_lon_offset, target2_lat, target2_lon);
        // step_main = 9;
        rov_heading((target_deg_relative-6.0)+ 33.0, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative)/0.5, 14); /////calibarte the 1.0(speed m/s)////////////////////end
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}


void startegy_main_autonomous_test() {
    switch (step_main)
        
    {
    case 1:
        printf("Step 1: Waiting for start button.\n");
        // manual_pix1();  
        // start_button(2);
        if(button == 1) {
            if(arm_pix1() && depth_hold_pix1()  ) //& depth_hold_pix1() 
            step_main = 2;
        }
        break;

    case 2:
        printf("Step 2\n");
        wait_sec(3.0, 3);
        // step_main = 3;
        break;

    case 3:
        printf("Step 3.\n");
        // printf("Depht: %f", depth); 
        // printf("Heading: %f", heading_deg);
        rov_target_depth(0.2, 4);
        // rov_heading(0.0, 3);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 4);
        // step_main = 4;
        break;

    case 4:
        printf("Step 4\n");
        get_distance_deg1(accurate_lat, accurate_lon, target1_lat, target1_lon);
        rov_heading(target_deg_relative, 5);

        
        // rov_move(0, 0, 0, 0, 0, 100);
        // wait_sec(5.0, 5);
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(5.0, 5);
        
        // step_main = 5;
        break;

    case 5:
        printf("Step 5.\n");
        // rov_move(0, 100, 0, 0, 0, 0);
        // wait_sec(15.0, 6);
        // rov_target_depth(0.1, 6);

        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(30.0, 22);
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative)/0.3, 14);/////calibarte the 1.0(speed m/s)

        // rov_heading(90.0, 6);
        // step_main = 6;
        break;

    case 6:
        printf("Step 6.\n");
        // rov_move(0, 0, 0, 0, 0, 0);
        rov_heading(90.0 + target_deg_relative, 7);
        // wait_sec(5.0, 7);
        // step_main = 7;
        // wait_sec(5.0, 7);
        // rov_heading(270.0, 7);
        break;

    case 7:
        printf("Step 7.\n");
        // step_main = 8;
        rov_move(0, 70, 0, 0, 0, -50); ////////////calibrate the speed, make sure it spin 4 meters diameter
        wait_sec(29.0, 8); ////////////////////////calibrate the timing, makesure it spin once
        // rov_target_depth(0.2, 8);
        break;

    case 8:
        printf("Step 8.\n");
        get_lat_lon_offset(accurate_lat, accurate_lon, target1_lat, target1_lon);
        get_distance_deg1(target1_lat_offset, target1_lon_offset, target2_lat, target2_lon);
        // step_main = 9;
        rov_heading(target_deg_relative, 9);
        // rov_move(0, 70, 0, 0, 0, 50);
        // wait_sec(5.0, 9);
        break;

    case 9:
        printf("Step 9.\n");
        // step_main = 10;
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec((target_distance_relative)/1.0, 14); /////calibarte the 1.0(speed m/s)////////////////////end
        // stabilize_pix1();
        // rov_target_depth(0.1, 10);
        // wait_sec(5.0, 10);
        break;

    case 10:
        printf("Step 10.\n");;
        // step_main = 11;
        rov_heading(182.0, 11);
        break;

    case 11:
        printf("Step 11.\n");
        rov_move(0, 100, 0, 0, 0, 0);
        wait_sec(15.0, 12);
        // step_main = 12;
        break;

    case 12:
        printf(" Step 12 \n");
        // step_main = 13;
        rov_heading(272.0, 13);
        break;

    case 13:
        printf(" Step 13 \n");
        // step_main = 14;
        rov_move(0, 98, 0, 0, 0, 0);
        wait_sec(15.0, 14);
        break;

    case 14:
        printf(" Step 14 \n");
        rov_move(0, 0, 0, 0, 0, 0);
        manual_pix1();
        disarm_pix1();
        // step_main = 15;
        break;

    case 15:
        printf("Step 15: Moving forward with South heading lock for 15 seconds.\n");
        step_main = 16;
        break;

    case 16:
        printf("Step 16: Stop and wait 2 seconds.\n");
        step_main = 17;
        break;

    case 17:
        printf("Step 17: Heading West and waiting 1 second.\n");
        step_main = 18;
        break;

    case 18:
        printf("Step 18: Moving forward with West heading lock for 15 seconds.\n");
        step_main = 19;
        break;

    case 19:
        printf("Step 19: Stop and wait 2 seconds.\n");
        step_main = 20;
        break;

    case 20:
        printf("Step 20: Surface or return to idle.\n");
        step_main = 21;
        break;

    case 21:
        printf("Step 21: Mission complete.\n");
        step_main = 22;
        break;

    case 22:
        printf("Step 22: Waiting (mission finished).\n");
        manual_pix1();
        break;

    default:
        printf("Unknown step_main: %d\n", step_main);
        break;
    }
}