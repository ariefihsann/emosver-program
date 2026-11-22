// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from rov_comm:msg/VisionData.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__VISION_DATA__BUILDER_HPP_
#define ROV_COMM__MSG__DETAIL__VISION_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "rov_comm/msg/detail/vision_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace rov_comm
{

namespace msg
{

namespace builder
{

class Init_VisionData_placeholder
{
public:
  explicit Init_VisionData_placeholder(::rov_comm::msg::VisionData & msg)
  : msg_(msg)
  {}
  ::rov_comm::msg::VisionData placeholder(::rov_comm::msg::VisionData::_placeholder_type arg)
  {
    msg_.placeholder = std::move(arg);
    return std::move(msg_);
  }

private:
  ::rov_comm::msg::VisionData msg_;
};

class Init_VisionData_header
{
public:
  Init_VisionData_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_VisionData_placeholder header(::rov_comm::msg::VisionData::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_VisionData_placeholder(msg_);
  }

private:
  ::rov_comm::msg::VisionData msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::rov_comm::msg::VisionData>()
{
  return rov_comm::msg::builder::Init_VisionData_header();
}

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__VISION_DATA__BUILDER_HPP_
