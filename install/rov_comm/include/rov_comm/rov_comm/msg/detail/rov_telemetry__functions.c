// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice
#include "rov_comm/msg/detail/rov_telemetry__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
rov_comm__msg__RovTelemetry__init(rov_comm__msg__RovTelemetry * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    rov_comm__msg__RovTelemetry__fini(msg);
    return false;
  }
  // pos_x
  // pos_y
  // pos_z
  // heading
  // depth
  // roll
  // pitch
  // battery_v
  // battery_pct
  // mission_state
  // arm_status
  // rs_pos_x
  // rs_pos_y
  // rs_pos_z
  // rs_roll
  // rs_pitch
  // rs_yaw
  // rs_valid
  return true;
}

void
rov_comm__msg__RovTelemetry__fini(rov_comm__msg__RovTelemetry * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // pos_x
  // pos_y
  // pos_z
  // heading
  // depth
  // roll
  // pitch
  // battery_v
  // battery_pct
  // mission_state
  // arm_status
  // rs_pos_x
  // rs_pos_y
  // rs_pos_z
  // rs_roll
  // rs_pitch
  // rs_yaw
  // rs_valid
}

bool
rov_comm__msg__RovTelemetry__are_equal(const rov_comm__msg__RovTelemetry * lhs, const rov_comm__msg__RovTelemetry * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // pos_x
  if (lhs->pos_x != rhs->pos_x) {
    return false;
  }
  // pos_y
  if (lhs->pos_y != rhs->pos_y) {
    return false;
  }
  // pos_z
  if (lhs->pos_z != rhs->pos_z) {
    return false;
  }
  // heading
  if (lhs->heading != rhs->heading) {
    return false;
  }
  // depth
  if (lhs->depth != rhs->depth) {
    return false;
  }
  // roll
  if (lhs->roll != rhs->roll) {
    return false;
  }
  // pitch
  if (lhs->pitch != rhs->pitch) {
    return false;
  }
  // battery_v
  if (lhs->battery_v != rhs->battery_v) {
    return false;
  }
  // battery_pct
  if (lhs->battery_pct != rhs->battery_pct) {
    return false;
  }
  // mission_state
  if (lhs->mission_state != rhs->mission_state) {
    return false;
  }
  // arm_status
  if (lhs->arm_status != rhs->arm_status) {
    return false;
  }
  // rs_pos_x
  if (lhs->rs_pos_x != rhs->rs_pos_x) {
    return false;
  }
  // rs_pos_y
  if (lhs->rs_pos_y != rhs->rs_pos_y) {
    return false;
  }
  // rs_pos_z
  if (lhs->rs_pos_z != rhs->rs_pos_z) {
    return false;
  }
  // rs_roll
  if (lhs->rs_roll != rhs->rs_roll) {
    return false;
  }
  // rs_pitch
  if (lhs->rs_pitch != rhs->rs_pitch) {
    return false;
  }
  // rs_yaw
  if (lhs->rs_yaw != rhs->rs_yaw) {
    return false;
  }
  // rs_valid
  if (lhs->rs_valid != rhs->rs_valid) {
    return false;
  }
  return true;
}

bool
rov_comm__msg__RovTelemetry__copy(
  const rov_comm__msg__RovTelemetry * input,
  rov_comm__msg__RovTelemetry * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // pos_x
  output->pos_x = input->pos_x;
  // pos_y
  output->pos_y = input->pos_y;
  // pos_z
  output->pos_z = input->pos_z;
  // heading
  output->heading = input->heading;
  // depth
  output->depth = input->depth;
  // roll
  output->roll = input->roll;
  // pitch
  output->pitch = input->pitch;
  // battery_v
  output->battery_v = input->battery_v;
  // battery_pct
  output->battery_pct = input->battery_pct;
  // mission_state
  output->mission_state = input->mission_state;
  // arm_status
  output->arm_status = input->arm_status;
  // rs_pos_x
  output->rs_pos_x = input->rs_pos_x;
  // rs_pos_y
  output->rs_pos_y = input->rs_pos_y;
  // rs_pos_z
  output->rs_pos_z = input->rs_pos_z;
  // rs_roll
  output->rs_roll = input->rs_roll;
  // rs_pitch
  output->rs_pitch = input->rs_pitch;
  // rs_yaw
  output->rs_yaw = input->rs_yaw;
  // rs_valid
  output->rs_valid = input->rs_valid;
  return true;
}

rov_comm__msg__RovTelemetry *
rov_comm__msg__RovTelemetry__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__RovTelemetry * msg = (rov_comm__msg__RovTelemetry *)allocator.allocate(sizeof(rov_comm__msg__RovTelemetry), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rov_comm__msg__RovTelemetry));
  bool success = rov_comm__msg__RovTelemetry__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rov_comm__msg__RovTelemetry__destroy(rov_comm__msg__RovTelemetry * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rov_comm__msg__RovTelemetry__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rov_comm__msg__RovTelemetry__Sequence__init(rov_comm__msg__RovTelemetry__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__RovTelemetry * data = NULL;

  if (size) {
    data = (rov_comm__msg__RovTelemetry *)allocator.zero_allocate(size, sizeof(rov_comm__msg__RovTelemetry), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rov_comm__msg__RovTelemetry__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rov_comm__msg__RovTelemetry__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
rov_comm__msg__RovTelemetry__Sequence__fini(rov_comm__msg__RovTelemetry__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      rov_comm__msg__RovTelemetry__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

rov_comm__msg__RovTelemetry__Sequence *
rov_comm__msg__RovTelemetry__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__RovTelemetry__Sequence * array = (rov_comm__msg__RovTelemetry__Sequence *)allocator.allocate(sizeof(rov_comm__msg__RovTelemetry__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rov_comm__msg__RovTelemetry__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rov_comm__msg__RovTelemetry__Sequence__destroy(rov_comm__msg__RovTelemetry__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rov_comm__msg__RovTelemetry__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rov_comm__msg__RovTelemetry__Sequence__are_equal(const rov_comm__msg__RovTelemetry__Sequence * lhs, const rov_comm__msg__RovTelemetry__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rov_comm__msg__RovTelemetry__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rov_comm__msg__RovTelemetry__Sequence__copy(
  const rov_comm__msg__RovTelemetry__Sequence * input,
  rov_comm__msg__RovTelemetry__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rov_comm__msg__RovTelemetry);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rov_comm__msg__RovTelemetry * data =
      (rov_comm__msg__RovTelemetry *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rov_comm__msg__RovTelemetry__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rov_comm__msg__RovTelemetry__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rov_comm__msg__RovTelemetry__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
