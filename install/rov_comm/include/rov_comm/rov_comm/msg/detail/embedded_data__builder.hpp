// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rov_comm:msg/EmbeddedData.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__BUILDER_HPP_
#define ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rov_comm/msg/detail/embedded_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rov_comm
{

namespace msg
{

namespace builder
{

class Init_EmbeddedData_arm_status
{
public:
  explicit Init_EmbeddedData_arm_status(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  ::rov_comm::msg::EmbeddedData arm_status(::rov_comm::msg::EmbeddedData::_arm_status_type arg)
  {
    msg_.arm_status = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_battery_pct
{
public:
  explicit Init_EmbeddedData_battery_pct(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_arm_status battery_pct(::rov_comm::msg::EmbeddedData::_battery_pct_type arg)
  {
    msg_.battery_pct = std::move(arg);
    return Init_EmbeddedData_arm_status(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_battery_v
{
public:
  explicit Init_EmbeddedData_battery_v(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_battery_pct battery_v(::rov_comm::msg::EmbeddedData::_battery_v_type arg)
  {
    msg_.battery_v = std::move(arg);
    return Init_EmbeddedData_battery_pct(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_pitch
{
public:
  explicit Init_EmbeddedData_pitch(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_battery_v pitch(::rov_comm::msg::EmbeddedData::_pitch_type arg)
  {
    msg_.pitch = std::move(arg);
    return Init_EmbeddedData_battery_v(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_roll
{
public:
  explicit Init_EmbeddedData_roll(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_pitch roll(::rov_comm::msg::EmbeddedData::_roll_type arg)
  {
    msg_.roll = std::move(arg);
    return Init_EmbeddedData_pitch(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_depth
{
public:
  explicit Init_EmbeddedData_depth(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_roll depth(::rov_comm::msg::EmbeddedData::_depth_type arg)
  {
    msg_.depth = std::move(arg);
    return Init_EmbeddedData_roll(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_heading
{
public:
  explicit Init_EmbeddedData_heading(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_depth heading(::rov_comm::msg::EmbeddedData::_heading_type arg)
  {
    msg_.heading = std::move(arg);
    return Init_EmbeddedData_depth(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_pos_z
{
public:
  explicit Init_EmbeddedData_pos_z(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_heading pos_z(::rov_comm::msg::EmbeddedData::_pos_z_type arg)
  {
    msg_.pos_z = std::move(arg);
    return Init_EmbeddedData_heading(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_pos_y
{
public:
  explicit Init_EmbeddedData_pos_y(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_pos_z pos_y(::rov_comm::msg::EmbeddedData::_pos_y_type arg)
  {
    msg_.pos_y = std::move(arg);
    return Init_EmbeddedData_pos_z(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_pos_x
{
public:
  explicit Init_EmbeddedData_pos_x(::rov_comm::msg::EmbeddedData & msg)
  : msg_(msg)
  {}
  Init_EmbeddedData_pos_y pos_x(::rov_comm::msg::EmbeddedData::_pos_x_type arg)
  {
    msg_.pos_x = std::move(arg);
    return Init_EmbeddedData_pos_y(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

class Init_EmbeddedData_header
{
public:
  Init_EmbeddedData_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_EmbeddedData_pos_x header(::rov_comm::msg::EmbeddedData::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_EmbeddedData_pos_x(msg_);
  }

private:
  ::rov_comm::msg::EmbeddedData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rov_comm::msg::EmbeddedData>()
{
  return rov_comm::msg::builder::Init_EmbeddedData_header();
}

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__BUILDER_HPP_
