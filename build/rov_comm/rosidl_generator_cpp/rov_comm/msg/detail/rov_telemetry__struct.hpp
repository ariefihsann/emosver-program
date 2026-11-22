// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_HPP_
#define ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__rov_comm__msg__RovTelemetry __attribute__((deprecated))
#else
# define DEPRECATED__rov_comm__msg__RovTelemetry __declspec(deprecated)
#endif

namespace rov_comm
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct RovTelemetry_
{
  using Type = RovTelemetry_<ContainerAllocator>;

  explicit RovTelemetry_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->pos_x = 0.0f;
      this->pos_y = 0.0f;
      this->pos_z = 0.0f;
      this->heading = 0.0f;
      this->depth = 0.0f;
      this->roll = 0.0f;
      this->pitch = 0.0f;
      this->battery_v = 0.0f;
      this->battery_pct = 0.0f;
      this->mission_state = 0l;
      this->arm_status = false;
      this->rs_pos_x = 0.0f;
      this->rs_pos_y = 0.0f;
      this->rs_pos_z = 0.0f;
      this->rs_roll = 0.0f;
      this->rs_pitch = 0.0f;
      this->rs_yaw = 0.0f;
      this->rs_valid = false;
    }
  }

  explicit RovTelemetry_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->pos_x = 0.0f;
      this->pos_y = 0.0f;
      this->pos_z = 0.0f;
      this->heading = 0.0f;
      this->depth = 0.0f;
      this->roll = 0.0f;
      this->pitch = 0.0f;
      this->battery_v = 0.0f;
      this->battery_pct = 0.0f;
      this->mission_state = 0l;
      this->arm_status = false;
      this->rs_pos_x = 0.0f;
      this->rs_pos_y = 0.0f;
      this->rs_pos_z = 0.0f;
      this->rs_roll = 0.0f;
      this->rs_pitch = 0.0f;
      this->rs_yaw = 0.0f;
      this->rs_valid = false;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _pos_x_type =
    float;
  _pos_x_type pos_x;
  using _pos_y_type =
    float;
  _pos_y_type pos_y;
  using _pos_z_type =
    float;
  _pos_z_type pos_z;
  using _heading_type =
    float;
  _heading_type heading;
  using _depth_type =
    float;
  _depth_type depth;
  using _roll_type =
    float;
  _roll_type roll;
  using _pitch_type =
    float;
  _pitch_type pitch;
  using _battery_v_type =
    float;
  _battery_v_type battery_v;
  using _battery_pct_type =
    float;
  _battery_pct_type battery_pct;
  using _mission_state_type =
    int32_t;
  _mission_state_type mission_state;
  using _arm_status_type =
    bool;
  _arm_status_type arm_status;
  using _rs_pos_x_type =
    float;
  _rs_pos_x_type rs_pos_x;
  using _rs_pos_y_type =
    float;
  _rs_pos_y_type rs_pos_y;
  using _rs_pos_z_type =
    float;
  _rs_pos_z_type rs_pos_z;
  using _rs_roll_type =
    float;
  _rs_roll_type rs_roll;
  using _rs_pitch_type =
    float;
  _rs_pitch_type rs_pitch;
  using _rs_yaw_type =
    float;
  _rs_yaw_type rs_yaw;
  using _rs_valid_type =
    bool;
  _rs_valid_type rs_valid;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__pos_x(
    const float & _arg)
  {
    this->pos_x = _arg;
    return *this;
  }
  Type & set__pos_y(
    const float & _arg)
  {
    this->pos_y = _arg;
    return *this;
  }
  Type & set__pos_z(
    const float & _arg)
  {
    this->pos_z = _arg;
    return *this;
  }
  Type & set__heading(
    const float & _arg)
  {
    this->heading = _arg;
    return *this;
  }
  Type & set__depth(
    const float & _arg)
  {
    this->depth = _arg;
    return *this;
  }
  Type & set__roll(
    const float & _arg)
  {
    this->roll = _arg;
    return *this;
  }
  Type & set__pitch(
    const float & _arg)
  {
    this->pitch = _arg;
    return *this;
  }
  Type & set__battery_v(
    const float & _arg)
  {
    this->battery_v = _arg;
    return *this;
  }
  Type & set__battery_pct(
    const float & _arg)
  {
    this->battery_pct = _arg;
    return *this;
  }
  Type & set__mission_state(
    const int32_t & _arg)
  {
    this->mission_state = _arg;
    return *this;
  }
  Type & set__arm_status(
    const bool & _arg)
  {
    this->arm_status = _arg;
    return *this;
  }
  Type & set__rs_pos_x(
    const float & _arg)
  {
    this->rs_pos_x = _arg;
    return *this;
  }
  Type & set__rs_pos_y(
    const float & _arg)
  {
    this->rs_pos_y = _arg;
    return *this;
  }
  Type & set__rs_pos_z(
    const float & _arg)
  {
    this->rs_pos_z = _arg;
    return *this;
  }
  Type & set__rs_roll(
    const float & _arg)
  {
    this->rs_roll = _arg;
    return *this;
  }
  Type & set__rs_pitch(
    const float & _arg)
  {
    this->rs_pitch = _arg;
    return *this;
  }
  Type & set__rs_yaw(
    const float & _arg)
  {
    this->rs_yaw = _arg;
    return *this;
  }
  Type & set__rs_valid(
    const bool & _arg)
  {
    this->rs_valid = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rov_comm::msg::RovTelemetry_<ContainerAllocator> *;
  using ConstRawPtr =
    const rov_comm::msg::RovTelemetry_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rov_comm::msg::RovTelemetry_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rov_comm::msg::RovTelemetry_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rov_comm__msg__RovTelemetry
    std::shared_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rov_comm__msg__RovTelemetry
    std::shared_ptr<rov_comm::msg::RovTelemetry_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const RovTelemetry_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->pos_x != other.pos_x) {
      return false;
    }
    if (this->pos_y != other.pos_y) {
      return false;
    }
    if (this->pos_z != other.pos_z) {
      return false;
    }
    if (this->heading != other.heading) {
      return false;
    }
    if (this->depth != other.depth) {
      return false;
    }
    if (this->roll != other.roll) {
      return false;
    }
    if (this->pitch != other.pitch) {
      return false;
    }
    if (this->battery_v != other.battery_v) {
      return false;
    }
    if (this->battery_pct != other.battery_pct) {
      return false;
    }
    if (this->mission_state != other.mission_state) {
      return false;
    }
    if (this->arm_status != other.arm_status) {
      return false;
    }
    if (this->rs_pos_x != other.rs_pos_x) {
      return false;
    }
    if (this->rs_pos_y != other.rs_pos_y) {
      return false;
    }
    if (this->rs_pos_z != other.rs_pos_z) {
      return false;
    }
    if (this->rs_roll != other.rs_roll) {
      return false;
    }
    if (this->rs_pitch != other.rs_pitch) {
      return false;
    }
    if (this->rs_yaw != other.rs_yaw) {
      return false;
    }
    if (this->rs_valid != other.rs_valid) {
      return false;
    }
    return true;
  }
  bool operator!=(const RovTelemetry_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct RovTelemetry_

// alias to use template instance with default allocator
using RovTelemetry =
  rov_comm::msg::RovTelemetry_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_HPP_
