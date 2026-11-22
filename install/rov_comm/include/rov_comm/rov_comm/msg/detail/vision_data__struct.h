// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rov_comm:msg/VisionData.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__VISION_DATA__STRUCT_H_
#define ROV_COMM__MSG__DETAIL__VISION_DATA__STRUCT_H_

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

/// Struct defined in msg/VisionData in the package rov_comm.
/**
  * VisionData.msg
  * Data dari VisionNode → BrokerNode
  * Topic: /rov/internal/vision
 */
typedef struct rov_comm__msg__VisionData
{
  std_msgs__msg__Header header;
  /// TODO: Isi sesuai output vision pipeline ROV Anda
  /// Contoh:
  /// bool    object_detected
  /// float32 object_x
  /// float32 object_y
  /// float32 object_dist
  /// int32   object_class
  /// Placeholder agar file valid saat build
  bool placeholder;
} rov_comm__msg__VisionData;

// Struct for a sequence of rov_comm__msg__VisionData.
typedef struct rov_comm__msg__VisionData__Sequence
{
  rov_comm__msg__VisionData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rov_comm__msg__VisionData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__VISION_DATA__STRUCT_H_
