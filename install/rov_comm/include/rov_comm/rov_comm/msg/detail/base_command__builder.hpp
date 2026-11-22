// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__BASE_COMMAND__BUILDER_HPP_
#define ROV_COMM__MSG__DETAIL__BASE_COMMAND__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rov_comm/msg/detail/base_command__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rov_comm
{

namespace msg
{

namespace builder
{

class Init_BaseCommand_gripper
{
public:
  explicit Init_BaseCommand_gripper(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  ::rov_comm::msg::BaseCommand gripper(::rov_comm::msg::BaseCommand::_gripper_type arg)
  {
    msg_.gripper = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_controller_handler
{
public:
  explicit Init_BaseCommand_controller_handler(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_gripper controller_handler(::rov_comm::msg::BaseCommand::_controller_handler_type arg)
  {
    msg_.controller_handler = std::move(arg);
    return Init_BaseCommand_gripper(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_home
{
public:
  explicit Init_BaseCommand_home(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_controller_handler home(::rov_comm::msg::BaseCommand::_home_type arg)
  {
    msg_.home = std::move(arg);
    return Init_BaseCommand_controller_handler(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_r3
{
public:
  explicit Init_BaseCommand_r3(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_home r3(::rov_comm::msg::BaseCommand::_r3_type arg)
  {
    msg_.r3 = std::move(arg);
    return Init_BaseCommand_home(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_l3
{
public:
  explicit Init_BaseCommand_l3(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_r3 l3(::rov_comm::msg::BaseCommand::_l3_type arg)
  {
    msg_.l3 = std::move(arg);
    return Init_BaseCommand_r3(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_start
{
public:
  explicit Init_BaseCommand_start(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_l3 start(::rov_comm::msg::BaseCommand::_start_type arg)
  {
    msg_.start = std::move(arg);
    return Init_BaseCommand_l3(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_select
{
public:
  explicit Init_BaseCommand_select(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_start select(::rov_comm::msg::BaseCommand::_select_type arg)
  {
    msg_.select = std::move(arg);
    return Init_BaseCommand_start(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_r2_btn
{
public:
  explicit Init_BaseCommand_r2_btn(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_select r2_btn(::rov_comm::msg::BaseCommand::_r2_btn_type arg)
  {
    msg_.r2_btn = std::move(arg);
    return Init_BaseCommand_select(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_l2_btn
{
public:
  explicit Init_BaseCommand_l2_btn(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_r2_btn l2_btn(::rov_comm::msg::BaseCommand::_l2_btn_type arg)
  {
    msg_.l2_btn = std::move(arg);
    return Init_BaseCommand_r2_btn(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_r1
{
public:
  explicit Init_BaseCommand_r1(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_l2_btn r1(::rov_comm::msg::BaseCommand::_r1_type arg)
  {
    msg_.r1 = std::move(arg);
    return Init_BaseCommand_l2_btn(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_l1
{
public:
  explicit Init_BaseCommand_l1(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_r1 l1(::rov_comm::msg::BaseCommand::_l1_type arg)
  {
    msg_.l1 = std::move(arg);
    return Init_BaseCommand_r1(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_square
{
public:
  explicit Init_BaseCommand_square(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_l1 square(::rov_comm::msg::BaseCommand::_square_type arg)
  {
    msg_.square = std::move(arg);
    return Init_BaseCommand_l1(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_triangle
{
public:
  explicit Init_BaseCommand_triangle(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_square triangle(::rov_comm::msg::BaseCommand::_triangle_type arg)
  {
    msg_.triangle = std::move(arg);
    return Init_BaseCommand_square(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_circle
{
public:
  explicit Init_BaseCommand_circle(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_triangle circle(::rov_comm::msg::BaseCommand::_circle_type arg)
  {
    msg_.circle = std::move(arg);
    return Init_BaseCommand_triangle(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cross
{
public:
  explicit Init_BaseCommand_cross(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_circle cross(::rov_comm::msg::BaseCommand::_cross_type arg)
  {
    msg_.cross = std::move(arg);
    return Init_BaseCommand_circle(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_dpad_y
{
public:
  explicit Init_BaseCommand_dpad_y(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cross dpad_y(::rov_comm::msg::BaseCommand::_dpad_y_type arg)
  {
    msg_.dpad_y = std::move(arg);
    return Init_BaseCommand_cross(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_dpad_x
{
public:
  explicit Init_BaseCommand_dpad_x(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_dpad_y dpad_x(::rov_comm::msg::BaseCommand::_dpad_x_type arg)
  {
    msg_.dpad_x = std::move(arg);
    return Init_BaseCommand_dpad_y(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_r2
{
public:
  explicit Init_BaseCommand_r2(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_dpad_x r2(::rov_comm::msg::BaseCommand::_r2_type arg)
  {
    msg_.r2 = std::move(arg);
    return Init_BaseCommand_dpad_x(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_l2
{
public:
  explicit Init_BaseCommand_l2(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_r2 l2(::rov_comm::msg::BaseCommand::_l2_type arg)
  {
    msg_.l2 = std::move(arg);
    return Init_BaseCommand_r2(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_right_y
{
public:
  explicit Init_BaseCommand_right_y(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_l2 right_y(::rov_comm::msg::BaseCommand::_right_y_type arg)
  {
    msg_.right_y = std::move(arg);
    return Init_BaseCommand_l2(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_right_x
{
public:
  explicit Init_BaseCommand_right_x(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_right_y right_x(::rov_comm::msg::BaseCommand::_right_x_type arg)
  {
    msg_.right_x = std::move(arg);
    return Init_BaseCommand_right_y(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_left_y
{
public:
  explicit Init_BaseCommand_left_y(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_right_x left_y(::rov_comm::msg::BaseCommand::_left_y_type arg)
  {
    msg_.left_y = std::move(arg);
    return Init_BaseCommand_right_x(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_left_x
{
public:
  explicit Init_BaseCommand_left_x(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_left_y left_x(::rov_comm::msg::BaseCommand::_left_x_type arg)
  {
    msg_.left_x = std::move(arg);
    return Init_BaseCommand_left_y(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_mission_state
{
public:
  explicit Init_BaseCommand_mission_state(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_left_x mission_state(::rov_comm::msg::BaseCommand::_mission_state_type arg)
  {
    msg_.mission_state = std::move(arg);
    return Init_BaseCommand_left_x(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_arming
{
public:
  explicit Init_BaseCommand_arming(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_mission_state arming(::rov_comm::msg::BaseCommand::_arming_type arg)
  {
    msg_.arming = std::move(arg);
    return Init_BaseCommand_mission_state(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_state
{
public:
  explicit Init_BaseCommand_state(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_arming state(::rov_comm::msg::BaseCommand::_state_type arg)
  {
    msg_.state = std::move(arg);
    return Init_BaseCommand_arming(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_mode
{
public:
  explicit Init_BaseCommand_mode(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_state mode(::rov_comm::msg::BaseCommand::_mode_type arg)
  {
    msg_.mode = std::move(arg);
    return Init_BaseCommand_state(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_roll
{
public:
  explicit Init_BaseCommand_cmd_roll(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_mode cmd_roll(::rov_comm::msg::BaseCommand::_cmd_roll_type arg)
  {
    msg_.cmd_roll = std::move(arg);
    return Init_BaseCommand_mode(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_pitch
{
public:
  explicit Init_BaseCommand_cmd_pitch(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_roll cmd_pitch(::rov_comm::msg::BaseCommand::_cmd_pitch_type arg)
  {
    msg_.cmd_pitch = std::move(arg);
    return Init_BaseCommand_cmd_roll(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_yaw
{
public:
  explicit Init_BaseCommand_cmd_yaw(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_pitch cmd_yaw(::rov_comm::msg::BaseCommand::_cmd_yaw_type arg)
  {
    msg_.cmd_yaw = std::move(arg);
    return Init_BaseCommand_cmd_pitch(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_thruster
{
public:
  explicit Init_BaseCommand_thruster(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_yaw thruster(::rov_comm::msg::BaseCommand::_thruster_type arg)
  {
    msg_.thruster = std::move(arg);
    return Init_BaseCommand_cmd_yaw(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_throttle
{
public:
  explicit Init_BaseCommand_cmd_throttle(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_thruster cmd_throttle(::rov_comm::msg::BaseCommand::_cmd_throttle_type arg)
  {
    msg_.cmd_throttle = std::move(arg);
    return Init_BaseCommand_thruster(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_lateral
{
public:
  explicit Init_BaseCommand_cmd_lateral(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_throttle cmd_lateral(::rov_comm::msg::BaseCommand::_cmd_lateral_type arg)
  {
    msg_.cmd_lateral = std::move(arg);
    return Init_BaseCommand_cmd_throttle(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_cmd_forward
{
public:
  explicit Init_BaseCommand_cmd_forward(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_lateral cmd_forward(::rov_comm::msg::BaseCommand::_cmd_forward_type arg)
  {
    msg_.cmd_forward = std::move(arg);
    return Init_BaseCommand_cmd_lateral(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_e_stop
{
public:
  explicit Init_BaseCommand_e_stop(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_cmd_forward e_stop(::rov_comm::msg::BaseCommand::_e_stop_type arg)
  {
    msg_.e_stop = std::move(arg);
    return Init_BaseCommand_cmd_forward(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_target_pixhawk
{
public:
  explicit Init_BaseCommand_target_pixhawk(::rov_comm::msg::BaseCommand & msg)
  : msg_(msg)
  {}
  Init_BaseCommand_e_stop target_pixhawk(::rov_comm::msg::BaseCommand::_target_pixhawk_type arg)
  {
    msg_.target_pixhawk = std::move(arg);
    return Init_BaseCommand_e_stop(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

class Init_BaseCommand_header
{
public:
  Init_BaseCommand_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BaseCommand_target_pixhawk header(::rov_comm::msg::BaseCommand::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_BaseCommand_target_pixhawk(msg_);
  }

private:
  ::rov_comm::msg::BaseCommand msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rov_comm::msg::BaseCommand>()
{
  return rov_comm::msg::builder::Init_BaseCommand_header();
}

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__BASE_COMMAND__BUILDER_HPP_
