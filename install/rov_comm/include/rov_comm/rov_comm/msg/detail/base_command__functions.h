// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__DETAIL__BASE_COMMAND__FUNCTIONS_H_
#define ROV_COMM__MSG__DETAIL__BASE_COMMAND__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "rov_comm/msg/rosidl_generator_c__visibility_control.h"

#include "rov_comm/msg/detail/base_command__struct.h"

/// Initialize msg/BaseCommand message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * rov_comm__msg__BaseCommand
 * )) before or use
 * rov_comm__msg__BaseCommand__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__BaseCommand__init(rov_comm__msg__BaseCommand * msg);

/// Finalize msg/BaseCommand message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__BaseCommand__fini(rov_comm__msg__BaseCommand * msg);

/// Create msg/BaseCommand message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * rov_comm__msg__BaseCommand__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
rov_comm__msg__BaseCommand *
rov_comm__msg__BaseCommand__create();

/// Destroy msg/BaseCommand message.
/**
 * It calls
 * rov_comm__msg__BaseCommand__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__BaseCommand__destroy(rov_comm__msg__BaseCommand * msg);

/// Check for msg/BaseCommand message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__BaseCommand__are_equal(const rov_comm__msg__BaseCommand * lhs, const rov_comm__msg__BaseCommand * rhs);

/// Copy a msg/BaseCommand message.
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
rov_comm__msg__BaseCommand__copy(
  const rov_comm__msg__BaseCommand * input,
  rov_comm__msg__BaseCommand * output);

/// Initialize array of msg/BaseCommand messages.
/**
 * It allocates the memory for the number of elements and calls
 * rov_comm__msg__BaseCommand__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__BaseCommand__Sequence__init(rov_comm__msg__BaseCommand__Sequence * array, size_t size);

/// Finalize array of msg/BaseCommand messages.
/**
 * It calls
 * rov_comm__msg__BaseCommand__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__BaseCommand__Sequence__fini(rov_comm__msg__BaseCommand__Sequence * array);

/// Create array of msg/BaseCommand messages.
/**
 * It allocates the memory for the array and calls
 * rov_comm__msg__BaseCommand__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
rov_comm__msg__BaseCommand__Sequence *
rov_comm__msg__BaseCommand__Sequence__create(size_t size);

/// Destroy array of msg/BaseCommand messages.
/**
 * It calls
 * rov_comm__msg__BaseCommand__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
void
rov_comm__msg__BaseCommand__Sequence__destroy(rov_comm__msg__BaseCommand__Sequence * array);

/// Check for msg/BaseCommand message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_rov_comm
bool
rov_comm__msg__BaseCommand__Sequence__are_equal(const rov_comm__msg__BaseCommand__Sequence * lhs, const rov_comm__msg__BaseCommand__Sequence * rhs);

/// Copy an array of msg/BaseCommand messages.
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
rov_comm__msg__BaseCommand__Sequence__copy(
  const rov_comm__msg__BaseCommand__Sequence * input,
  rov_comm__msg__BaseCommand__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__DETAIL__BASE_COMMAND__FUNCTIONS_H_
