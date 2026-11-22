// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rov_comm:msg/EmbeddedData.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__STRUCT_H_
#define ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__STRUCT_H_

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

/// Struct defined in msg/EmbeddedData in the package rov_comm.
/**
  * EmbeddedData.msg
  * Data dari EmbeddedNode → BrokerNode
  * Topic: /rov/internal/embedded
 */
typedef struct rov_comm__msg__EmbeddedData
{
  std_msgs__msg__Header header;
  /// --- Posisi & Orientasi (IMU / DVL) ---
  float pos_x;
  float pos_y;
  float pos_z;
  float heading;
  float depth;
  float roll;
  float pitch;
  /// --- Baterai ---
  float battery_v;
  float battery_pct;
  /// --- Status ---
  bool arm_status;
} rov_comm__msg__EmbeddedData;

// Struct for a sequence of rov_comm__msg__EmbeddedData.
typedef struct rov_comm__msg__EmbeddedData__Sequence
{
  rov_comm__msg__EmbeddedData * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rov_comm__msg__EmbeddedData__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__EMBEDDED_DATA__STRUCT_H_
