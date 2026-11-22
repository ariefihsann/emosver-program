// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__TRAITS_HPP_
#define ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rov_comm/msg/detail/rov_telemetry__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace rov_comm
{

namespace msg
{

inline void to_flow_style_yaml(
  const RovTelemetry & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: pos_x
  {
    out << "pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_x, out);
    out << ", ";
  }

  // member: pos_y
  {
    out << "pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_y, out);
    out << ", ";
  }

  // member: pos_z
  {
    out << "pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_z, out);
    out << ", ";
  }

  // member: heading
  {
    out << "heading: ";
    rosidl_generator_traits::value_to_yaml(msg.heading, out);
    out << ", ";
  }

  // member: depth
  {
    out << "depth: ";
    rosidl_generator_traits::value_to_yaml(msg.depth, out);
    out << ", ";
  }

  // member: roll
  {
    out << "roll: ";
    rosidl_generator_traits::value_to_yaml(msg.roll, out);
    out << ", ";
  }

  // member: pitch
  {
    out << "pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch, out);
    out << ", ";
  }

  // member: battery_v
  {
    out << "battery_v: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_v, out);
    out << ", ";
  }

  // member: battery_pct
  {
    out << "battery_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_pct, out);
    out << ", ";
  }

  // member: mission_state
  {
    out << "mission_state: ";
    rosidl_generator_traits::value_to_yaml(msg.mission_state, out);
    out << ", ";
  }

  // member: arm_status
  {
    out << "arm_status: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_status, out);
    out << ", ";
  }

  // member: rs_pos_x
  {
    out << "rs_pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_x, out);
    out << ", ";
  }

  // member: rs_pos_y
  {
    out << "rs_pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_y, out);
    out << ", ";
  }

  // member: rs_pos_z
  {
    out << "rs_pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_z, out);
    out << ", ";
  }

  // member: rs_roll
  {
    out << "rs_roll: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_roll, out);
    out << ", ";
  }

  // member: rs_pitch
  {
    out << "rs_pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pitch, out);
    out << ", ";
  }

  // member: rs_yaw
  {
    out << "rs_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_yaw, out);
    out << ", ";
  }

  // member: rs_valid
  {
    out << "rs_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_valid, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const RovTelemetry & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: pos_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_x, out);
    out << "\n";
  }

  // member: pos_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_y, out);
    out << "\n";
  }

  // member: pos_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.pos_z, out);
    out << "\n";
  }

  // member: heading
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "heading: ";
    rosidl_generator_traits::value_to_yaml(msg.heading, out);
    out << "\n";
  }

  // member: depth
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "depth: ";
    rosidl_generator_traits::value_to_yaml(msg.depth, out);
    out << "\n";
  }

  // member: roll
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "roll: ";
    rosidl_generator_traits::value_to_yaml(msg.roll, out);
    out << "\n";
  }

  // member: pitch
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.pitch, out);
    out << "\n";
  }

  // member: battery_v
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "battery_v: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_v, out);
    out << "\n";
  }

  // member: battery_pct
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "battery_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.battery_pct, out);
    out << "\n";
  }

  // member: mission_state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mission_state: ";
    rosidl_generator_traits::value_to_yaml(msg.mission_state, out);
    out << "\n";
  }

  // member: arm_status
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arm_status: ";
    rosidl_generator_traits::value_to_yaml(msg.arm_status, out);
    out << "\n";
  }

  // member: rs_pos_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_pos_x: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_x, out);
    out << "\n";
  }

  // member: rs_pos_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_pos_y: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_y, out);
    out << "\n";
  }

  // member: rs_pos_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_pos_z: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pos_z, out);
    out << "\n";
  }

  // member: rs_roll
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_roll: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_roll, out);
    out << "\n";
  }

  // member: rs_pitch
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_pitch, out);
    out << "\n";
  }

  // member: rs_yaw
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_yaw, out);
    out << "\n";
  }

  // member: rs_valid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rs_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.rs_valid, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const RovTelemetry & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace rov_comm

namespace rosidl_generator_traits
{

[[deprecated("use rov_comm::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const rov_comm::msg::RovTelemetry & msg,
  std::ostream & out, size_t indentation = 0)
{
  rov_comm::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rov_comm::msg::to_yaml() instead")]]
inline std::string to_yaml(const rov_comm::msg::RovTelemetry & msg)
{
  return rov_comm::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rov_comm::msg::RovTelemetry>()
{
  return "rov_comm::msg::RovTelemetry";
}

template<>
inline const char * name<rov_comm::msg::RovTelemetry>()
{
  return "rov_comm/msg/RovTelemetry";
}

template<>
struct has_fixed_size<rov_comm::msg::RovTelemetry>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<rov_comm::msg::RovTelemetry>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<rov_comm::msg::RovTelemetry>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__TRAITS_HPP_
