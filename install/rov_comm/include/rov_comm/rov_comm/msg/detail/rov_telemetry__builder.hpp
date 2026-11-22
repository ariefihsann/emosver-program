// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__BUILDER_HPP_
#define ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rov_comm/msg/detail/rov_telemetry__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rov_comm
{

namespace msg
{

namespace builder
{

class Init_RovTelemetry_rs_valid
{
public:
  explicit Init_RovTelemetry_rs_valid(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  ::rov_comm::msg::RovTelemetry rs_valid(::rov_comm::msg::RovTelemetry::_rs_valid_type arg)
  {
    msg_.rs_valid = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_yaw
{
public:
  explicit Init_RovTelemetry_rs_yaw(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_valid rs_yaw(::rov_comm::msg::RovTelemetry::_rs_yaw_type arg)
  {
    msg_.rs_yaw = std::move(arg);
    return Init_RovTelemetry_rs_valid(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_pitch
{
public:
  explicit Init_RovTelemetry_rs_pitch(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_yaw rs_pitch(::rov_comm::msg::RovTelemetry::_rs_pitch_type arg)
  {
    msg_.rs_pitch = std::move(arg);
    return Init_RovTelemetry_rs_yaw(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_roll
{
public:
  explicit Init_RovTelemetry_rs_roll(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_pitch rs_roll(::rov_comm::msg::RovTelemetry::_rs_roll_type arg)
  {
    msg_.rs_roll = std::move(arg);
    return Init_RovTelemetry_rs_pitch(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_pos_z
{
public:
  explicit Init_RovTelemetry_rs_pos_z(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_roll rs_pos_z(::rov_comm::msg::RovTelemetry::_rs_pos_z_type arg)
  {
    msg_.rs_pos_z = std::move(arg);
    return Init_RovTelemetry_rs_roll(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_pos_y
{
public:
  explicit Init_RovTelemetry_rs_pos_y(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_pos_z rs_pos_y(::rov_comm::msg::RovTelemetry::_rs_pos_y_type arg)
  {
    msg_.rs_pos_y = std::move(arg);
    return Init_RovTelemetry_rs_pos_z(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_rs_pos_x
{
public:
  explicit Init_RovTelemetry_rs_pos_x(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_pos_y rs_pos_x(::rov_comm::msg::RovTelemetry::_rs_pos_x_type arg)
  {
    msg_.rs_pos_x = std::move(arg);
    return Init_RovTelemetry_rs_pos_y(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_arm_status
{
public:
  explicit Init_RovTelemetry_arm_status(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_rs_pos_x arm_status(::rov_comm::msg::RovTelemetry::_arm_status_type arg)
  {
    msg_.arm_status = std::move(arg);
    return Init_RovTelemetry_rs_pos_x(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_mission_state
{
public:
  explicit Init_RovTelemetry_mission_state(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_arm_status mission_state(::rov_comm::msg::RovTelemetry::_mission_state_type arg)
  {
    msg_.mission_state = std::move(arg);
    return Init_RovTelemetry_arm_status(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_battery_pct
{
public:
  explicit Init_RovTelemetry_battery_pct(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_mission_state battery_pct(::rov_comm::msg::RovTelemetry::_battery_pct_type arg)
  {
    msg_.battery_pct = std::move(arg);
    return Init_RovTelemetry_mission_state(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_battery_v
{
public:
  explicit Init_RovTelemetry_battery_v(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_battery_pct battery_v(::rov_comm::msg::RovTelemetry::_battery_v_type arg)
  {
    msg_.battery_v = std::move(arg);
    return Init_RovTelemetry_battery_pct(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_pitch
{
public:
  explicit Init_RovTelemetry_pitch(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_battery_v pitch(::rov_comm::msg::RovTelemetry::_pitch_type arg)
  {
    msg_.pitch = std::move(arg);
    return Init_RovTelemetry_battery_v(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_roll
{
public:
  explicit Init_RovTelemetry_roll(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_pitch roll(::rov_comm::msg::RovTelemetry::_roll_type arg)
  {
    msg_.roll = std::move(arg);
    return Init_RovTelemetry_pitch(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_depth
{
public:
  explicit Init_RovTelemetry_depth(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_roll depth(::rov_comm::msg::RovTelemetry::_depth_type arg)
  {
    msg_.depth = std::move(arg);
    return Init_RovTelemetry_roll(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_heading
{
public:
  explicit Init_RovTelemetry_heading(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_depth heading(::rov_comm::msg::RovTelemetry::_heading_type arg)
  {
    msg_.heading = std::move(arg);
    return Init_RovTelemetry_depth(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_pos_z
{
public:
  explicit Init_RovTelemetry_pos_z(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_heading pos_z(::rov_comm::msg::RovTelemetry::_pos_z_type arg)
  {
    msg_.pos_z = std::move(arg);
    return Init_RovTelemetry_heading(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_pos_y
{
public:
  explicit Init_RovTelemetry_pos_y(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_pos_z pos_y(::rov_comm::msg::RovTelemetry::_pos_y_type arg)
  {
    msg_.pos_y = std::move(arg);
    return Init_RovTelemetry_pos_z(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_pos_x
{
public:
  explicit Init_RovTelemetry_pos_x(::rov_comm::msg::RovTelemetry & msg)
  : msg_(msg)
  {}
  Init_RovTelemetry_pos_y pos_x(::rov_comm::msg::RovTelemetry::_pos_x_type arg)
  {
    msg_.pos_x = std::move(arg);
    return Init_RovTelemetry_pos_y(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

class Init_RovTelemetry_header
{
public:
  Init_RovTelemetry_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RovTelemetry_pos_x header(::rov_comm::msg::RovTelemetry::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RovTelemetry_pos_x(msg_);
  }

private:
  ::rov_comm::msg::RovTelemetry msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rov_comm::msg::RovTelemetry>()
{
  return rov_comm::msg::builder::Init_RovTelemetry_header();
}

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__BUILDER_HPP_
