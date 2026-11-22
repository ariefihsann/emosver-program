// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__FUNCTIONS_H_
#define ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "rov_comm/msg/rosidl_generator_c__visibility_control.h"

#include "rov_comm/msg/detail/rov_telemetry__struct.h"

/// Initialize msg/RovTelemetry message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * rov_comm__msg__RovTelemetry
 * )) before or use
 * rov_comm__msg__RovTelemetry__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__init(rov_comm__msg__RovTelemetry * msg);

/// Finalize msg/RovTelemetry message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__RovTelemetry__fini(rov_comm__msg__RovTelemetry * msg);

/// Create msg/RovTelemetry message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * rov_comm__msg__RovTelemetry__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
rov_comm__msg__RovTelemetry *
rov_comm__msg__RovTelemetry__create();

/// Destroy msg/RovTelemetry message.
/**
 * It calls
 * rov_comm__msg__RovTelemetry__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__RovTelemetry__destroy(rov_comm__msg__RovTelemetry * msg);

/// Check for msg/RovTelemetry message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__are_equal(const rov_comm__msg__RovTelemetry * lhs, const rov_comm__msg__RovTelemetry * rhs);

/// Copy a msg/RovTelemetry message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__copy(
  const rov_comm__msg__RovTelemetry * input,
  rov_comm__msg__RovTelemetry * output);

/// Initialize array of msg/RovTelemetry messages.
/**
 * It allocates the memory for the number of elements and calls
 * rov_comm__msg__RovTelemetry__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__Sequence__init(rov_comm__msg__RovTelemetry__Sequence * array, size_t size);

/// Finalize array of msg/RovTelemetry messages.
/**
 * It calls
 * rov_comm__msg__RovTelemetry__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__RovTelemetry__Sequence__fini(rov_comm__msg__RovTelemetry__Sequence * array);

/// Create array of msg/RovTelemetry messages.
/**
 * It allocates the memory for the array and calls
 * rov_comm__msg__RovTelemetry__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
rov_comm__msg__RovTelemetry__Sequence *
rov_comm__msg__RovTelemetry__Sequence__create(size_t size);

/// Destroy array of msg/RovTelemetry messages.
/**
 * It calls
 * rov_comm__msg__RovTelemetry__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__RovTelemetry__Sequence__destroy(rov_comm__msg__RovTelemetry__Sequence * array);

/// Check for msg/RovTelemetry message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__Sequence__are_equal(const rov_comm__msg__RovTelemetry__Sequence * lhs, const rov_comm__msg__RovTelemetry__Sequence * rhs);

/// Copy an array of msg/RovTelemetry messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__RovTelemetry__Sequence__copy(
  const rov_comm__msg__RovTelemetry__Sequence * input,
  rov_comm__msg__RovTelemetry__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__ROV_TELEMETRY__FUNCTIONS_H_
