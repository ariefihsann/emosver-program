// NOLINT: This file starts with a BOM since it contain non-ASCII characters
// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_H_
#define ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_H_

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

/// Struct defined in msg/RovTelemetry in the package rov_comm.
/**
  * RovTelemetry.msg
  * Data telemetri yang dikirim ROV → Basestation
  * Topic: /rov/telemetry{id}
 */
typedef struct rov_comm__msg__RovTelemetry
{
  std_msgs__msg__Header header;
  /// Posisi X (meter, dari origin)
  float pos_x;
  /// Posisi Y (meter)
  float pos_y;
  /// Posisi Z / depth (meter, positif = ke bawah)
  float pos_z;
  /// Heading / yaw (derajat, 0-360)
  float heading;
  /// Kedalaman aktual dari sensor pressure (meter)
  float depth;
  /// Roll (derajat)
  float roll;
  /// Pitch (derajat)
  float pitch;
  /// Tegangan baterai (Volt)
  float battery_v;
  /// Persentase baterai (0.0 - 100.0)
  float battery_pct;
  /// State mesin misi ROV
  int32_t mission_state;
  /// true = ROV dalam kondisi armed/aktif
  bool arm_status;
  float rs_pos_x;
  float rs_pos_y;
  float rs_pos_z;
  float rs_roll;
  float rs_pitch;
  float rs_yaw;
  bool rs_valid;
} rov_comm__msg__RovTelemetry;

// Struct for a sequence of rov_comm__msg__RovTelemetry.
typedef struct rov_comm__msg__RovTelemetry__Sequence
{
  rov_comm__msg__RovTelemetry * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} rov_comm__msg__RovTelemetry__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__STRUCT_H_
