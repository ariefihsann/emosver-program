// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from rov_comm:msg/VisionData.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__VISION_DATA__TRAITS_HPP_
#define ROV_COMM__MSG__DETAIL__VISION_DATA__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "rov_comm/msg/detail/vision_data__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"

namespace rov_comm
{

namespace msg
{

inline void to_flow_style_yaml(
  const VisionData & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: placeholder
  {
    out << "placeholder: ";
    rosidl_generator_traits::value_to_yaml(msg.placeholder, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const VisionData & msg,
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

  // member: placeholder
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "placeholder: ";
    rosidl_generator_traits::value_to_yaml(msg.placeholder, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const VisionData & msg, bool use_flow_style = false)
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
  const rov_comm::msg::VisionData & msg,
  std::ostream & out, size_t indentation = 0)
{
  rov_comm::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use rov_comm::msg::to_yaml() instead")]]
inline std::string to_yaml(const rov_comm::msg::VisionData & msg)
{
  return rov_comm::msg::to_yaml(msg);
}

template<>
inline const char * data_type<rov_comm::msg::VisionData>()
{
  return "rov_comm::msg::VisionData";
}

template<>
inline const char * name<rov_comm::msg::VisionData>()
{
  return "rov_comm/msg/VisionData";
}

template<>
struct has_fixed_size<rov_comm::msg::VisionData>
  : std::integral_constant<bool, has_fixed_size<std_msgs::msg::Header>::value> {};

template<>
struct has_bounded_size<rov_comm::msg::VisionData>
  : std::integral_constant<bool, has_bounded_size<std_msgs::msg::Header>::value> {};

template<>
struct is_message<rov_comm::msg::VisionData>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // ROV_COMM__MSG__DETAIL__VISION_DATA__TRAITS_HPP_
