// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_H_
#define ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"

/// Struct defined in msg/BaseCommand in the package rov_comm.
typedef struct rov_comm__msg__BaseCommand
{
  std_msgs__msg__Header header;
  int8_t target_pixhawk;
  bool e_stop;
  float cmd_forward;
  float cmd_lateral;
  float cmd_throttle;
  float thruster[6];
  float cmd_yaw;
  float cmd_pitch;
  float cmd_roll;
  int32_t mode;
  int32_t state;
  int32_t arming;
  int32_t mission_state;
  /// Left stick horizontal  (+right / -left)
  float left_x;
  /// Left stick vertical    (+up / -down)
  float left_y;
  /// Right stick horizontal (+right / -left)
  float right_x;
  /// Right stick vertical   (+up / -down)
  float right_y;
  float l2;
  float r2;
  /// +1.0 = right, -1.0 = left
  float dpad_x;
  /// +1.0 = up,    -1.0 = down
  float dpad_y;
  bool cross;
  bool circle;
  bool triangle;
  bool square;
  bool l1;
  bool r1;
  /// L2 as digital button
  bool l2_btn;
  /// R2 as digital button
  bool r2_btn;
  bool select;
  bool start;
  /// Left stick click
  bool l3;
  /// Right stick click
  bool r3;
  bool home;
  int8_t controller_handler;
  float gripper[2];
} rov_comm__msg__BaseCommand;

// Struct for a sequence of rov_comm__msg__BaseCommand.
typedef struct rov_comm__msg__BaseCommand__Sequence
{
  rov_comm__msg__BaseCommand * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rov_comm__msg__BaseCommand__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__BASE_COMMAND__STRUCT_H_
