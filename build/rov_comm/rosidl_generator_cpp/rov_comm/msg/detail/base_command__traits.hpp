// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__BASE_COMMAND__TRAITS_HPP_
#define ROV_COMM__MSG__DETAIL__BASE_COMMAND__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rov_comm/msg/detail/base_command__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace rov_comm
{

namespace msg
{

inline void to_flow_style_yaml(
  const BaseCommand & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: target_pixhawk
  {
    out << "target_pixhawk: ";
    rosidl_generator_traits::value_to_yaml(msg.target_pixhawk, out);
    out << ", ";
  }

  // member: e_stop
  {
    out << "e_stop: ";
    rosidl_generator_traits::value_to_yaml(msg.e_stop, out);
    out << ", ";
  }

  // member: cmd_forward
  {
    out << "cmd_forward: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_forward, out);
    out << ", ";
  }

  // member: cmd_lateral
  {
    out << "cmd_lateral: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_lateral, out);
    out << ", ";
  }

  // member: cmd_throttle
  {
    out << "cmd_throttle: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_throttle, out);
    out << ", ";
  }

  // member: thruster
  {
    if (msg.thruster.size() == 0) {
      out << "thruster: []";
    } else {
      out << "thruster: [";
      size_t pending_items = msg.thruster.size();
      for (auto item : msg.thruster) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: cmd_yaw
  {
    out << "cmd_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_yaw, out);
    out << ", ";
  }

  // member: cmd_pitch
  {
    out << "cmd_pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_pitch, out);
    out << ", ";
  }

  // member: cmd_roll
  {
    out << "cmd_roll: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_roll, out);
    out << ", ";
  }

  // member: mode
  {
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << ", ";
  }

  // member: state
  {
    out << "state: ";
    rosidl_generator_traits::value_to_yaml(msg.state, out);
    out << ", ";
  }

  // member: arming
  {
    out << "arming: ";
    rosidl_generator_traits::value_to_yaml(msg.arming, out);
    out << ", ";
  }

  // member: mission_state
  {
    out << "mission_state: ";
    rosidl_generator_traits::value_to_yaml(msg.mission_state, out);
    out << ", ";
  }

  // member: left_x
  {
    out << "left_x: ";
    rosidl_generator_traits::value_to_yaml(msg.left_x, out);
    out << ", ";
  }

  // member: left_y
  {
    out << "left_y: ";
    rosidl_generator_traits::value_to_yaml(msg.left_y, out);
    out << ", ";
  }

  // member: right_x
  {
    out << "right_x: ";
    rosidl_generator_traits::value_to_yaml(msg.right_x, out);
    out << ", ";
  }

  // member: right_y
  {
    out << "right_y: ";
    rosidl_generator_traits::value_to_yaml(msg.right_y, out);
    out << ", ";
  }

  // member: l2
  {
    out << "l2: ";
    rosidl_generator_traits::value_to_yaml(msg.l2, out);
    out << ", ";
  }

  // member: r2
  {
    out << "r2: ";
    rosidl_generator_traits::value_to_yaml(msg.r2, out);
    out << ", ";
  }

  // member: dpad_x
  {
    out << "dpad_x: ";
    rosidl_generator_traits::value_to_yaml(msg.dpad_x, out);
    out << ", ";
  }

  // member: dpad_y
  {
    out << "dpad_y: ";
    rosidl_generator_traits::value_to_yaml(msg.dpad_y, out);
    out << ", ";
  }

  // member: cross
  {
    out << "cross: ";
    rosidl_generator_traits::value_to_yaml(msg.cross, out);
    out << ", ";
  }

  // member: circle
  {
    out << "circle: ";
    rosidl_generator_traits::value_to_yaml(msg.circle, out);
    out << ", ";
  }

  // member: triangle
  {
    out << "triangle: ";
    rosidl_generator_traits::value_to_yaml(msg.triangle, out);
    out << ", ";
  }

  // member: square
  {
    out << "square: ";
    rosidl_generator_traits::value_to_yaml(msg.square, out);
    out << ", ";
  }

  // member: l1
  {
    out << "l1: ";
    rosidl_generator_traits::value_to_yaml(msg.l1, out);
    out << ", ";
  }

  // member: r1
  {
    out << "r1: ";
    rosidl_generator_traits::value_to_yaml(msg.r1, out);
    out << ", ";
  }

  // member: l2_btn
  {
    out << "l2_btn: ";
    rosidl_generator_traits::value_to_yaml(msg.l2_btn, out);
    out << ", ";
  }

  // member: r2_btn
  {
    out << "r2_btn: ";
    rosidl_generator_traits::value_to_yaml(msg.r2_btn, out);
    out << ", ";
  }

  // member: select
  {
    out << "select: ";
    rosidl_generator_traits::value_to_yaml(msg.select, out);
    out << ", ";
  }

  // member: start
  {
    out << "start: ";
    rosidl_generator_traits::value_to_yaml(msg.start, out);
    out << ", ";
  }

  // member: l3
  {
    out << "l3: ";
    rosidl_generator_traits::value_to_yaml(msg.l3, out);
    out << ", ";
  }

  // member: r3
  {
    out << "r3: ";
    rosidl_generator_traits::value_to_yaml(msg.r3, out);
    out << ", ";
  }

  // member: home
  {
    out << "home: ";
    rosidl_generator_traits::value_to_yaml(msg.home, out);
    out << ", ";
  }

  // member: controller_handler
  {
    out << "controller_handler: ";
    rosidl_generator_traits::value_to_yaml(msg.controller_handler, out);
    out << ", ";
  }

  // member: gripper
  {
    if (msg.gripper.size() == 0) {
      out << "gripper: []";
    } else {
      out << "gripper: [";
      size_t pending_items = msg.gripper.size();
      for (auto item : msg.gripper) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const BaseCommand & msg,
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

  // member: target_pixhawk
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_pixhawk: ";
    rosidl_generator_traits::value_to_yaml(msg.target_pixhawk, out);
    out << "\n";
  }

  // member: e_stop
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "e_stop: ";
    rosidl_generator_traits::value_to_yaml(msg.e_stop, out);
    out << "\n";
  }

  // member: cmd_forward
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_forward: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_forward, out);
    out << "\n";
  }

  // member: cmd_lateral
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_lateral: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_lateral, out);
    out << "\n";
  }

  // member: cmd_throttle
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_throttle: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_throttle, out);
    out << "\n";
  }

  // member: thruster
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.thruster.size() == 0) {
      out << "thruster: []\n";
    } else {
      out << "thruster:\n";
      for (auto item : msg.thruster) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }

  // member: cmd_yaw
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_yaw: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_yaw, out);
    out << "\n";
  }

  // member: cmd_pitch
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_pitch: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_pitch, out);
    out << "\n";
  }

  // member: cmd_roll
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cmd_roll: ";
    rosidl_generator_traits::value_to_yaml(msg.cmd_roll, out);
    out << "\n";
  }

  // member: mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "mode: ";
    rosidl_generator_traits::value_to_yaml(msg.mode, out);
    out << "\n";
  }

  // member: state
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "state: ";
    rosidl_generator_traits::value_to_yaml(msg.state, out);
    out << "\n";
  }

  // member: arming
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "arming: ";
    rosidl_generator_traits::value_to_yaml(msg.arming, out);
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

  // member: left_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "left_x: ";
    rosidl_generator_traits::value_to_yaml(msg.left_x, out);
    out << "\n";
  }

  // member: left_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "left_y: ";
    rosidl_generator_traits::value_to_yaml(msg.left_y, out);
    out << "\n";
  }

  // member: right_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "right_x: ";
    rosidl_generator_traits::value_to_yaml(msg.right_x, out);
    out << "\n";
  }

  // member: right_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "right_y: ";
    rosidl_generator_traits::value_to_yaml(msg.right_y, out);
    out << "\n";
  }

  // member: l2
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "l2: ";
    rosidl_generator_traits::value_to_yaml(msg.l2, out);
    out << "\n";
  }

  // member: r2
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "r2: ";
    rosidl_generator_traits::value_to_yaml(msg.r2, out);
    out << "\n";
  }

  // member: dpad_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dpad_x: ";
    rosidl_generator_traits::value_to_yaml(msg.dpad_x, out);
    out << "\n";
  }

  // member: dpad_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "dpad_y: ";
    rosidl_generator_traits::value_to_yaml(msg.dpad_y, out);
    out << "\n";
  }

  // member: cross
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "cross: ";
    rosidl_generator_traits::value_to_yaml(msg.cross, out);
    out << "\n";
  }

  // member: circle
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "circle: ";
    rosidl_generator_traits::value_to_yaml(msg.circle, out);
    out << "\n";
  }

  // member: triangle
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "triangle: ";
    rosidl_generator_traits::value_to_yaml(msg.triangle, out);
    out << "\n";
  }

  // member: square
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "square: ";
    rosidl_generator_traits::value_to_yaml(msg.square, out);
    out << "\n";
  }

  // member: l1
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "l1: ";
    rosidl_generator_traits::value_to_yaml(msg.l1, out);
    out << "\n";
  }

  // member: r1
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "r1: ";
    rosidl_generator_traits::value_to_yaml(msg.r1, out);
    out << "\n";
  }

  // member: l2_btn
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "l2_btn: ";
    rosidl_generator_traits::value_to_yaml(msg.l2_btn, out);
    out << "\n";
  }

  // member: r2_btn
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "r2_btn: ";
    rosidl_generator_traits::value_to_yaml(msg.r2_btn, out);
    out << "\n";
  }

  // member: select
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "select: ";
    rosidl_generator_traits::value_to_yaml(msg.select, out);
    out << "\n";
  }

  // member: start
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "start: ";
    rosidl_generator_traits::value_to_yaml(msg.start, out);
    out << "\n";
  }

  // member: l3
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "l3: ";
    rosidl_generator_traits::value_to_yaml(msg.l3, out);
    out << "\n";
  }

  // member: r3
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "r3: ";
    rosidl_generator_traits::value_to_yaml(msg.r3, out);
    out << "\n";
  }

  // member: home
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "home: ";
    rosidl_generator_traits::value_to_yaml(msg.home, out);
    out << "\n";
  }

  // member: controller_handler
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "controller_handler: ";
    rosidl_generator_traits::value_to_yaml(msg.controller_handler, out);
    out << "\n";
  }

  // member: gripper
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.gripper.size() == 0) {
      out << "gripper: []\n";
    } else {
      out << "gripper:\n";
      for (auto item : msg.gripper) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const BaseCommand & msg, bool use_flow_style = false)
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
  const rov_comm::msg::BaseCommand & msg,
  std::ostream & out, size_t indentation = 0)
{
  rov_comm::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rov_comm::msg::to_yaml() instead")]]
inline std::string to_yaml(const rov_comm::msg::BaseCommand & msg)
{
  return rov_comm::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rov_comm::msg::BaseCommand>()
{
  return "rov_comm::msg::BaseCommand";
}

template<>
inline const char * name<rov_comm::msg::BaseCommand>()
{
  return "rov_comm/msg/BaseCommand";
}

template<>
struct has_fixed_size<rov_comm::msg::BaseCommand>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<rov_comm::msg::BaseCommand>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<rov_comm::msg::BaseCommand>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROV_COMM__MSG__DETAIL__BASE_COMMAND__TRAITS_HPP_
