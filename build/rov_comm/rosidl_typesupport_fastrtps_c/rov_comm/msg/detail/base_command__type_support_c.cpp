// generated from rosidl_typesupport_fastrtps_c/resource/idl__type_support_c.cpp.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice
#include "rov_comm/msg/detail/base_command__rosidl_typesupport_fastrtps_c.h"


#include <cassert>
#include <limits>
#include <string>
#include "rosidl_typesupport_fastrtps_c/identifier.h"
#include "rosidl_typesupport_fastrtps_c/wstring_conversion.hpp"
#include "rosidl_typesupport_fastrtps_cpp/message_type_support.h"
#include "rov_comm/msg/rosidl_typesupport_fastrtps_c__visibility_control.h"
#include "rov_comm/msg/detail/base_command__struct.h"
#include "rov_comm/msg/detail/base_command__functions.h"
#include "fastcdr/Cdr.h"

#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-parameter"
# ifdef __clang__
#  pragma clang diagnostic ignored "-Wdeprecated-register"
#  pragma clang diagnostic ignored "-Wreturn-type-c-linkage"
# endif
#endif
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif

// includes and forward declarations of message dependencies and their conversion functions

#if defined(__cplusplus)
extern "C"
{
#endif

#include "std_msgs/msg/detail/header__functions.h"  // header

// forward declare type support functions
ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rov_comm
size_t get_serialized_size_std_msgs__msg__Header(
  const void * untyped_ros_message,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rov_comm
size_t max_serialized_size_std_msgs__msg__Header(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment);

ROSIDL_TYPESUPPORT_FASTRTPS_C_IMPORT_rov_comm
const rosidl_message_type_support_t *
  ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, std_msgs, msg, Header)();


using _BaseCommand__ros_msg_type = rov_comm__msg__BaseCommand;

static bool _BaseCommand__cdr_serialize(
  const void * untyped_ros_message,
  eprosima::fastcdr::Cdr & cdr)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  const _BaseCommand__ros_msg_type * ros_message = static_cast<const _BaseCommand__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_serialize(
        &ros_message->header, cdr))
    {
      return false;
    }
  }

  // Field name: target_pixhawk
  {
    cdr << ros_message->target_pixhawk;
  }

  // Field name: e_stop
  {
    cdr << (ros_message->e_stop ? true : false);
  }

  // Field name: cmd_forward
  {
    cdr << ros_message->cmd_forward;
  }

  // Field name: cmd_lateral
  {
    cdr << ros_message->cmd_lateral;
  }

  // Field name: cmd_throttle
  {
    cdr << ros_message->cmd_throttle;
  }

  // Field name: thruster
  {
    size_t size = 6;
    auto array_ptr = ros_message->thruster;
    cdr.serializeArray(array_ptr, size);
  }

  // Field name: cmd_yaw
  {
    cdr << ros_message->cmd_yaw;
  }

  // Field name: cmd_pitch
  {
    cdr << ros_message->cmd_pitch;
  }

  // Field name: cmd_roll
  {
    cdr << ros_message->cmd_roll;
  }

  // Field name: mode
  {
    cdr << ros_message->mode;
  }

  // Field name: state
  {
    cdr << ros_message->state;
  }

  // Field name: arming
  {
    cdr << ros_message->arming;
  }

  // Field name: mission_state
  {
    cdr << ros_message->mission_state;
  }

  // Field name: left_x
  {
    cdr << ros_message->left_x;
  }

  // Field name: left_y
  {
    cdr << ros_message->left_y;
  }

  // Field name: right_x
  {
    cdr << ros_message->right_x;
  }

  // Field name: right_y
  {
    cdr << ros_message->right_y;
  }

  // Field name: l2
  {
    cdr << ros_message->l2;
  }

  // Field name: r2
  {
    cdr << ros_message->r2;
  }

  // Field name: dpad_x
  {
    cdr << ros_message->dpad_x;
  }

  // Field name: dpad_y
  {
    cdr << ros_message->dpad_y;
  }

  // Field name: cross
  {
    cdr << (ros_message->cross ? true : false);
  }

  // Field name: circle
  {
    cdr << (ros_message->circle ? true : false);
  }

  // Field name: triangle
  {
    cdr << (ros_message->triangle ? true : false);
  }

  // Field name: square
  {
    cdr << (ros_message->square ? true : false);
  }

  // Field name: l1
  {
    cdr << (ros_message->l1 ? true : false);
  }

  // Field name: r1
  {
    cdr << (ros_message->r1 ? true : false);
  }

  // Field name: l2_btn
  {
    cdr << (ros_message->l2_btn ? true : false);
  }

  // Field name: r2_btn
  {
    cdr << (ros_message->r2_btn ? true : false);
  }

  // Field name: select
  {
    cdr << (ros_message->select ? true : false);
  }

  // Field name: start
  {
    cdr << (ros_message->start ? true : false);
  }

  // Field name: l3
  {
    cdr << (ros_message->l3 ? true : false);
  }

  // Field name: r3
  {
    cdr << (ros_message->r3 ? true : false);
  }

  // Field name: home
  {
    cdr << (ros_message->home ? true : false);
  }

  // Field name: controller_handler
  {
    cdr << ros_message->controller_handler;
  }

  // Field name: gripper
  {
    size_t size = 2;
    auto array_ptr = ros_message->gripper;
    cdr.serializeArray(array_ptr, size);
  }

  return true;
}

static bool _BaseCommand__cdr_deserialize(
  eprosima::fastcdr::Cdr & cdr,
  void * untyped_ros_message)
{
  if (!untyped_ros_message) {
    fprintf(stderr, "ros message handle is null\n");
    return false;
  }
  _BaseCommand__ros_msg_type * ros_message = static_cast<_BaseCommand__ros_msg_type *>(untyped_ros_message);
  // Field name: header
  {
    const message_type_support_callbacks_t * callbacks =
      static_cast<const message_type_support_callbacks_t *>(
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(
        rosidl_typesupport_fastrtps_c, std_msgs, msg, Header
      )()->data);
    if (!callbacks->cdr_deserialize(
        cdr, &ros_message->header))
    {
      return false;
    }
  }

  // Field name: target_pixhawk
  {
    cdr >> ros_message->target_pixhawk;
  }

  // Field name: e_stop
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->e_stop = tmp ? true : false;
  }

  // Field name: cmd_forward
  {
    cdr >> ros_message->cmd_forward;
  }

  // Field name: cmd_lateral
  {
    cdr >> ros_message->cmd_lateral;
  }

  // Field name: cmd_throttle
  {
    cdr >> ros_message->cmd_throttle;
  }

  // Field name: thruster
  {
    size_t size = 6;
    auto array_ptr = ros_message->thruster;
    cdr.deserializeArray(array_ptr, size);
  }

  // Field name: cmd_yaw
  {
    cdr >> ros_message->cmd_yaw;
  }

  // Field name: cmd_pitch
  {
    cdr >> ros_message->cmd_pitch;
  }

  // Field name: cmd_roll
  {
    cdr >> ros_message->cmd_roll;
  }

  // Field name: mode
  {
    cdr >> ros_message->mode;
  }

  // Field name: state
  {
    cdr >> ros_message->state;
  }

  // Field name: arming
  {
    cdr >> ros_message->arming;
  }

  // Field name: mission_state
  {
    cdr >> ros_message->mission_state;
  }

  // Field name: left_x
  {
    cdr >> ros_message->left_x;
  }

  // Field name: left_y
  {
    cdr >> ros_message->left_y;
  }

  // Field name: right_x
  {
    cdr >> ros_message->right_x;
  }

  // Field name: right_y
  {
    cdr >> ros_message->right_y;
  }

  // Field name: l2
  {
    cdr >> ros_message->l2;
  }

  // Field name: r2
  {
    cdr >> ros_message->r2;
  }

  // Field name: dpad_x
  {
    cdr >> ros_message->dpad_x;
  }

  // Field name: dpad_y
  {
    cdr >> ros_message->dpad_y;
  }

  // Field name: cross
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->cross = tmp ? true : false;
  }

  // Field name: circle
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->circle = tmp ? true : false;
  }

  // Field name: triangle
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->triangle = tmp ? true : false;
  }

  // Field name: square
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->square = tmp ? true : false;
  }

  // Field name: l1
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->l1 = tmp ? true : false;
  }

  // Field name: r1
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->r1 = tmp ? true : false;
  }

  // Field name: l2_btn
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->l2_btn = tmp ? true : false;
  }

  // Field name: r2_btn
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->r2_btn = tmp ? true : false;
  }

  // Field name: select
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->select = tmp ? true : false;
  }

  // Field name: start
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->start = tmp ? true : false;
  }

  // Field name: l3
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->l3 = tmp ? true : false;
  }

  // Field name: r3
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->r3 = tmp ? true : false;
  }

  // Field name: home
  {
    uint8_t tmp;
    cdr >> tmp;
    ros_message->home = tmp ? true : false;
  }

  // Field name: controller_handler
  {
    cdr >> ros_message->controller_handler;
  }

  // Field name: gripper
  {
    size_t size = 2;
    auto array_ptr = ros_message->gripper;
    cdr.deserializeArray(array_ptr, size);
  }

  return true;
}  // NOLINT(readability/fn_size)

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rov_comm
size_t get_serialized_size_rov_comm__msg__BaseCommand(
  const void * untyped_ros_message,
  size_t current_alignment)
{
  const _BaseCommand__ros_msg_type * ros_message = static_cast<const _BaseCommand__ros_msg_type *>(untyped_ros_message);
  (void)ros_message;
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  (void)padding;
  (void)wchar_size;

  // field.name header

  current_alignment += get_serialized_size_std_msgs__msg__Header(
    &(ros_message->header), current_alignment);
  // field.name target_pixhawk
  {
    size_t item_size = sizeof(ros_message->target_pixhawk);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name e_stop
  {
    size_t item_size = sizeof(ros_message->e_stop);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_forward
  {
    size_t item_size = sizeof(ros_message->cmd_forward);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_lateral
  {
    size_t item_size = sizeof(ros_message->cmd_lateral);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_throttle
  {
    size_t item_size = sizeof(ros_message->cmd_throttle);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name thruster
  {
    size_t array_size = 6;
    auto array_ptr = ros_message->thruster;
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_yaw
  {
    size_t item_size = sizeof(ros_message->cmd_yaw);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_pitch
  {
    size_t item_size = sizeof(ros_message->cmd_pitch);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cmd_roll
  {
    size_t item_size = sizeof(ros_message->cmd_roll);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name mode
  {
    size_t item_size = sizeof(ros_message->mode);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name state
  {
    size_t item_size = sizeof(ros_message->state);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name arming
  {
    size_t item_size = sizeof(ros_message->arming);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name mission_state
  {
    size_t item_size = sizeof(ros_message->mission_state);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name left_x
  {
    size_t item_size = sizeof(ros_message->left_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name left_y
  {
    size_t item_size = sizeof(ros_message->left_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name right_x
  {
    size_t item_size = sizeof(ros_message->right_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name right_y
  {
    size_t item_size = sizeof(ros_message->right_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name l2
  {
    size_t item_size = sizeof(ros_message->l2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name r2
  {
    size_t item_size = sizeof(ros_message->r2);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dpad_x
  {
    size_t item_size = sizeof(ros_message->dpad_x);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name dpad_y
  {
    size_t item_size = sizeof(ros_message->dpad_y);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name cross
  {
    size_t item_size = sizeof(ros_message->cross);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name circle
  {
    size_t item_size = sizeof(ros_message->circle);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name triangle
  {
    size_t item_size = sizeof(ros_message->triangle);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name square
  {
    size_t item_size = sizeof(ros_message->square);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name l1
  {
    size_t item_size = sizeof(ros_message->l1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name r1
  {
    size_t item_size = sizeof(ros_message->r1);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name l2_btn
  {
    size_t item_size = sizeof(ros_message->l2_btn);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name r2_btn
  {
    size_t item_size = sizeof(ros_message->r2_btn);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name select
  {
    size_t item_size = sizeof(ros_message->select);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name start
  {
    size_t item_size = sizeof(ros_message->start);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name l3
  {
    size_t item_size = sizeof(ros_message->l3);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name r3
  {
    size_t item_size = sizeof(ros_message->r3);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name home
  {
    size_t item_size = sizeof(ros_message->home);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name controller_handler
  {
    size_t item_size = sizeof(ros_message->controller_handler);
    current_alignment += item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }
  // field.name gripper
  {
    size_t array_size = 2;
    auto array_ptr = ros_message->gripper;
    (void)array_ptr;
    size_t item_size = sizeof(array_ptr[0]);
    current_alignment += array_size * item_size +
      eprosima::fastcdr::Cdr::alignment(current_alignment, item_size);
  }

  return current_alignment - initial_alignment;
}

static uint32_t _BaseCommand__get_serialized_size(const void * untyped_ros_message)
{
  return static_cast<uint32_t>(
    get_serialized_size_rov_comm__msg__BaseCommand(
      untyped_ros_message, 0));
}

ROSIDL_TYPESUPPORT_FASTRTPS_C_PUBLIC_rov_comm
size_t max_serialized_size_rov_comm__msg__BaseCommand(
  bool & full_bounded,
  bool & is_plain,
  size_t current_alignment)
{
  size_t initial_alignment = current_alignment;

  const size_t padding = 4;
  const size_t wchar_size = 4;
  size_t last_member_size = 0;
  (void)last_member_size;
  (void)padding;
  (void)wchar_size;

  full_bounded = true;
  is_plain = true;

  // member: header
  {
    size_t array_size = 1;


    last_member_size = 0;
    for (size_t index = 0; index < array_size; ++index) {
      bool inner_full_bounded;
      bool inner_is_plain;
      size_t inner_size;
      inner_size =
        max_serialized_size_std_msgs__msg__Header(
        inner_full_bounded, inner_is_plain, current_alignment);
      last_member_size += inner_size;
      current_alignment += inner_size;
      full_bounded &= inner_full_bounded;
      is_plain &= inner_is_plain;
    }
  }
  // member: target_pixhawk
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: e_stop
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: cmd_forward
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cmd_lateral
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cmd_throttle
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: thruster
  {
    size_t array_size = 6;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cmd_yaw
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cmd_pitch
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cmd_roll
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: mode
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: state
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: arming
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: mission_state
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: left_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: left_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: right_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: right_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: l2
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: r2
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dpad_x
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: dpad_y
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }
  // member: cross
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: circle
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: triangle
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: square
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: l1
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: r1
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: l2_btn
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: r2_btn
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: select
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: start
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: l3
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: r3
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: home
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: controller_handler
  {
    size_t array_size = 1;

    last_member_size = array_size * sizeof(uint8_t);
    current_alignment += array_size * sizeof(uint8_t);
  }
  // member: gripper
  {
    size_t array_size = 2;

    last_member_size = array_size * sizeof(uint32_t);
    current_alignment += array_size * sizeof(uint32_t) +
      eprosima::fastcdr::Cdr::alignment(current_alignment, sizeof(uint32_t));
  }

  size_t ret_val = current_alignment - initial_alignment;
  if (is_plain) {
    // All members are plain, and type is not empty.
    // We still need to check that the in-memory alignment
    // is the same as the CDR mandated alignment.
    using DataType = rov_comm__msg__BaseCommand;
    is_plain =
      (
      offsetof(DataType, gripper) +
      last_member_size
      ) == ret_val;
  }

  return ret_val;
}

static size_t _BaseCommand__max_serialized_size(char & bounds_info)
{
  bool full_bounded;
  bool is_plain;
  size_t ret_val;

  ret_val = max_serialized_size_rov_comm__msg__BaseCommand(
    full_bounded, is_plain, 0);

  bounds_info =
    is_plain ? ROSIDL_TYPESUPPORT_FASTRTPS_PLAIN_TYPE :
    full_bounded ? ROSIDL_TYPESUPPORT_FASTRTPS_BOUNDED_TYPE : ROSIDL_TYPESUPPORT_FASTRTPS_UNBOUNDED_TYPE;
  return ret_val;
}


static message_type_support_callbacks_t __callbacks_BaseCommand = {
  "rov_comm::msg",
  "BaseCommand",
  _BaseCommand__cdr_serialize,
  _BaseCommand__cdr_deserialize,
  _BaseCommand__get_serialized_size,
  _BaseCommand__max_serialized_size
};

static rosidl_message_type_support_t _BaseCommand__type_support = {
  rosidl_typesupport_fastrtps_c__identifier,
  &__callbacks_BaseCommand,
  get_message_typesupport_handle_function,
};

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, rov_comm, msg, BaseCommand)() {
  return &_BaseCommand__type_support;
}

#if defined(__cplusplus)
}
#endif
