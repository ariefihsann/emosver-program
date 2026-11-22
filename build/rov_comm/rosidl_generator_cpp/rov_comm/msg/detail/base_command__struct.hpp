// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_HPP_
#define ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_HPP_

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
# define DEPRECATED__rov_comm__msg__BaseCommand __attribute__((deprecated))
#else
# define DEPRECATED__rov_comm__msg__BaseCommand __declspec(deprecated)
#endif

namespace rov_comm
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct BaseCommand_
{
  using Type = BaseCommand_<ContainerAllocator>;

  explicit BaseCommand_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_pixhawk = 0;
      this->e_stop = false;
      this->cmd_forward = 0.0f;
      this->cmd_lateral = 0.0f;
      this->cmd_throttle = 0.0f;
      std::fill<typename std::array<float, 6>::iterator, float>(this->thruster.begin(), this->thruster.end(), 0.0f);
      this->cmd_yaw = 0.0f;
      this->cmd_pitch = 0.0f;
      this->cmd_roll = 0.0f;
      this->mode = 0l;
      this->state = 0l;
      this->arming = 0l;
      this->mission_state = 0l;
      this->left_x = 0.0f;
      this->left_y = 0.0f;
      this->right_x = 0.0f;
      this->right_y = 0.0f;
      this->l2 = 0.0f;
      this->r2 = 0.0f;
      this->dpad_x = 0.0f;
      this->dpad_y = 0.0f;
      this->cross = false;
      this->circle = false;
      this->triangle = false;
      this->square = false;
      this->l1 = false;
      this->r1 = false;
      this->l2_btn = false;
      this->r2_btn = false;
      this->select = false;
      this->start = false;
      this->l3 = false;
      this->r3 = false;
      this->home = false;
      this->controller_handler = 0;
      std::fill<typename std::array<float, 2>::iterator, float>(this->gripper.begin(), this->gripper.end(), 0.0f);
    }
  }

  explicit BaseCommand_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    thruster(_alloc),
    gripper(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_pixhawk = 0;
      this->e_stop = false;
      this->cmd_forward = 0.0f;
      this->cmd_lateral = 0.0f;
      this->cmd_throttle = 0.0f;
      std::fill<typename std::array<float, 6>::iterator, float>(this->thruster.begin(), this->thruster.end(), 0.0f);
      this->cmd_yaw = 0.0f;
      this->cmd_pitch = 0.0f;
      this->cmd_roll = 0.0f;
      this->mode = 0l;
      this->state = 0l;
      this->arming = 0l;
      this->mission_state = 0l;
      this->left_x = 0.0f;
      this->left_y = 0.0f;
      this->right_x = 0.0f;
      this->right_y = 0.0f;
      this->l2 = 0.0f;
      this->r2 = 0.0f;
      this->dpad_x = 0.0f;
      this->dpad_y = 0.0f;
      this->cross = false;
      this->circle = false;
      this->triangle = false;
      this->square = false;
      this->l1 = false;
      this->r1 = false;
      this->l2_btn = false;
      this->r2_btn = false;
      this->select = false;
      this->start = false;
      this->l3 = false;
      this->r3 = false;
      this->home = false;
      this->controller_handler = 0;
      std::fill<typename std::array<float, 2>::iterator, float>(this->gripper.begin(), this->gripper.end(), 0.0f);
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _target_pixhawk_type =
    int8_t;
  _target_pixhawk_type target_pixhawk;
  using _e_stop_type =
    bool;
  _e_stop_type e_stop;
  using _cmd_forward_type =
    float;
  _cmd_forward_type cmd_forward;
  using _cmd_lateral_type =
    float;
  _cmd_lateral_type cmd_lateral;
  using _cmd_throttle_type =
    float;
  _cmd_throttle_type cmd_throttle;
  using _thruster_type =
    std::array<float, 6>;
  _thruster_type thruster;
  using _cmd_yaw_type =
    float;
  _cmd_yaw_type cmd_yaw;
  using _cmd_pitch_type =
    float;
  _cmd_pitch_type cmd_pitch;
  using _cmd_roll_type =
    float;
  _cmd_roll_type cmd_roll;
  using _mode_type =
    int32_t;
  _mode_type mode;
  using _state_type =
    int32_t;
  _state_type state;
  using _arming_type =
    int32_t;
  _arming_type arming;
  using _mission_state_type =
    int32_t;
  _mission_state_type mission_state;
  using _left_x_type =
    float;
  _left_x_type left_x;
  using _left_y_type =
    float;
  _left_y_type left_y;
  using _right_x_type =
    float;
  _right_x_type right_x;
  using _right_y_type =
    float;
  _right_y_type right_y;
  using _l2_type =
    float;
  _l2_type l2;
  using _r2_type =
    float;
  _r2_type r2;
  using _dpad_x_type =
    float;
  _dpad_x_type dpad_x;
  using _dpad_y_type =
    float;
  _dpad_y_type dpad_y;
  using _cross_type =
    bool;
  _cross_type cross;
  using _circle_type =
    bool;
  _circle_type circle;
  using _triangle_type =
    bool;
  _triangle_type triangle;
  using _square_type =
    bool;
  _square_type square;
  using _l1_type =
    bool;
  _l1_type l1;
  using _r1_type =
    bool;
  _r1_type r1;
  using _l2_btn_type =
    bool;
  _l2_btn_type l2_btn;
  using _r2_btn_type =
    bool;
  _r2_btn_type r2_btn;
  using _select_type =
    bool;
  _select_type select;
  using _start_type =
    bool;
  _start_type start;
  using _l3_type =
    bool;
  _l3_type l3;
  using _r3_type =
    bool;
  _r3_type r3;
  using _home_type =
    bool;
  _home_type home;
  using _controller_handler_type =
    int8_t;
  _controller_handler_type controller_handler;
  using _gripper_type =
    std::array<float, 2>;
  _gripper_type gripper;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__target_pixhawk(
    const int8_t & _arg)
  {
    this->target_pixhawk = _arg;
    return *this;
  }
  Type & set__e_stop(
    const bool & _arg)
  {
    this->e_stop = _arg;
    return *this;
  }
  Type & set__cmd_forward(
    const float & _arg)
  {
    this->cmd_forward = _arg;
    return *this;
  }
  Type & set__cmd_lateral(
    const float & _arg)
  {
    this->cmd_lateral = _arg;
    return *this;
  }
  Type & set__cmd_throttle(
    const float & _arg)
  {
    this->cmd_throttle = _arg;
    return *this;
  }
  Type & set__thruster(
    const std::array<float, 6> & _arg)
  {
    this->thruster = _arg;
    return *this;
  }
  Type & set__cmd_yaw(
    const float & _arg)
  {
    this->cmd_yaw = _arg;
    return *this;
  }
  Type & set__cmd_pitch(
    const float & _arg)
  {
    this->cmd_pitch = _arg;
    return *this;
  }
  Type & set__cmd_roll(
    const float & _arg)
  {
    this->cmd_roll = _arg;
    return *this;
  }
  Type & set__mode(
    const int32_t & _arg)
  {
    this->mode = _arg;
    return *this;
  }
  Type & set__state(
    const int32_t & _arg)
  {
    this->state = _arg;
    return *this;
  }
  Type & set__arming(
    const int32_t & _arg)
  {
    this->arming = _arg;
    return *this;
  }
  Type & set__mission_state(
    const int32_t & _arg)
  {
    this->mission_state = _arg;
    return *this;
  }
  Type & set__left_x(
    const float & _arg)
  {
    this->left_x = _arg;
    return *this;
  }
  Type & set__left_y(
    const float & _arg)
  {
    this->left_y = _arg;
    return *this;
  }
  Type & set__right_x(
    const float & _arg)
  {
    this->right_x = _arg;
    return *this;
  }
  Type & set__right_y(
    const float & _arg)
  {
    this->right_y = _arg;
    return *this;
  }
  Type & set__l2(
    const float & _arg)
  {
    this->l2 = _arg;
    return *this;
  }
  Type & set__r2(
    const float & _arg)
  {
    this->r2 = _arg;
    return *this;
  }
  Type & set__dpad_x(
    const float & _arg)
  {
    this->dpad_x = _arg;
    return *this;
  }
  Type & set__dpad_y(
    const float & _arg)
  {
    this->dpad_y = _arg;
    return *this;
  }
  Type & set__cross(
    const bool & _arg)
  {
    this->cross = _arg;
    return *this;
  }
  Type & set__circle(
    const bool & _arg)
  {
    this->circle = _arg;
    return *this;
  }
  Type & set__triangle(
    const bool & _arg)
  {
    this->triangle = _arg;
    return *this;
  }
  Type & set__square(
    const bool & _arg)
  {
    this->square = _arg;
    return *this;
  }
  Type & set__l1(
    const bool & _arg)
  {
    this->l1 = _arg;
    return *this;
  }
  Type & set__r1(
    const bool & _arg)
  {
    this->r1 = _arg;
    return *this;
  }
  Type & set__l2_btn(
    const bool & _arg)
  {
    this->l2_btn = _arg;
    return *this;
  }
  Type & set__r2_btn(
    const bool & _arg)
  {
    this->r2_btn = _arg;
    return *this;
  }
  Type & set__select(
    const bool & _arg)
  {
    this->select = _arg;
    return *this;
  }
  Type & set__start(
    const bool & _arg)
  {
    this->start = _arg;
    return *this;
  }
  Type & set__l3(
    const bool & _arg)
  {
    this->l3 = _arg;
    return *this;
  }
  Type & set__r3(
    const bool & _arg)
  {
    this->r3 = _arg;
    return *this;
  }
  Type & set__home(
    const bool & _arg)
  {
    this->home = _arg;
    return *this;
  }
  Type & set__controller_handler(
    const int8_t & _arg)
  {
    this->controller_handler = _arg;
    return *this;
  }
  Type & set__gripper(
    const std::array<float, 2> & _arg)
  {
    this->gripper = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    rov_comm::msg::BaseCommand_<ContainerAllocator> *;
  using ConstRawPtr =
    const rov_comm::msg::BaseCommand_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      rov_comm::msg::BaseCommand_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      rov_comm::msg::BaseCommand_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__rov_comm__msg__BaseCommand
    std::shared_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__rov_comm__msg__BaseCommand
    std::shared_ptr<rov_comm::msg::BaseCommand_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const BaseCommand_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->target_pixhawk != other.target_pixhawk) {
      return false;
    }
    if (this->e_stop != other.e_stop) {
      return false;
    }
    if (this->cmd_forward != other.cmd_forward) {
      return false;
    }
    if (this->cmd_lateral != other.cmd_lateral) {
      return false;
    }
    if (this->cmd_throttle != other.cmd_throttle) {
      return false;
    }
    if (this->thruster != other.thruster) {
      return false;
    }
    if (this->cmd_yaw != other.cmd_yaw) {
      return false;
    }
    if (this->cmd_pitch != other.cmd_pitch) {
      return false;
    }
    if (this->cmd_roll != other.cmd_roll) {
      return false;
    }
    if (this->mode != other.mode) {
      return false;
    }
    if (this->state != other.state) {
      return false;
    }
    if (this->arming != other.arming) {
      return false;
    }
    if (this->mission_state != other.mission_state) {
      return false;
    }
    if (this->left_x != other.left_x) {
      return false;
    }
    if (this->left_y != other.left_y) {
      return false;
    }
    if (this->right_x != other.right_x) {
      return false;
    }
    if (this->right_y != other.right_y) {
      return false;
    }
    if (this->l2 != other.l2) {
      return false;
    }
    if (this->r2 != other.r2) {
      return false;
    }
    if (this->dpad_x != other.dpad_x) {
      return false;
    }
    if (this->dpad_y != other.dpad_y) {
      return false;
    }
    if (this->cross != other.cross) {
      return false;
    }
    if (this->circle != other.circle) {
      return false;
    }
    if (this->triangle != other.triangle) {
      return false;
    }
    if (this->square != other.square) {
      return false;
    }
    if (this->l1 != other.l1) {
      return false;
    }
    if (this->r1 != other.r1) {
      return false;
    }
    if (this->l2_btn != other.l2_btn) {
      return false;
    }
    if (this->r2_btn != other.r2_btn) {
      return false;
    }
    if (this->select != other.select) {
      return false;
    }
    if (this->start != other.start) {
      return false;
    }
    if (this->l3 != other.l3) {
      return false;
    }
    if (this->r3 != other.r3) {
      return false;
    }
    if (this->home != other.home) {
      return false;
    }
    if (this->controller_handler != other.controller_handler) {
      return false;
    }
    if (this->gripper != other.gripper) {
      return false;
    }
    return true;
  }
  bool operator!=(const BaseCommand_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct BaseCommand_

// alias to use template instance with default allocator
using BaseCommand =
  rov_comm::msg::BaseCommand_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace rov_comm

#endif  // ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_HPP_
