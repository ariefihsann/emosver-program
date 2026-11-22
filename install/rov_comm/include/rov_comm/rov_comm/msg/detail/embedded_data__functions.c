// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rov_comm:msg/EmbeddedData.idl
// generated code does not contain a copyright notice
#include "rov_comm/msg/detail/embedded_data__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
rov_comm__msg__EmbeddedData__init(rov_comm__msg__EmbeddedData * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    rov_comm__msg__EmbeddedData__fini(msg);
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
  // arm_status
  return true;
}

void
rov_comm__msg__EmbeddedData__fini(rov_comm__msg__EmbeddedData * msg)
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
  // arm_status
}

bool
rov_comm__msg__EmbeddedData__are_equal(const rov_comm__msg__EmbeddedData * lhs, const rov_comm__msg__EmbeddedData * rhs)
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
  // arm_status
  if (lhs->arm_status != rhs->arm_status) {
    return false;
  }
  return true;
}

bool
rov_comm__msg__EmbeddedData__copy(
  const rov_comm__msg__EmbeddedData * input,
  rov_comm__msg__EmbeddedData * output)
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
  // arm_status
  output->arm_status = input->arm_status;
  return true;
}

rov_comm__msg__EmbeddedData *
rov_comm__msg__EmbeddedData__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__EmbeddedData * msg = (rov_comm__msg__EmbeddedData *)allocator.allocate(sizeof(rov_comm__msg__EmbeddedData), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rov_comm__msg__EmbeddedData));
  bool success = rov_comm__msg__EmbeddedData__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rov_comm__msg__EmbeddedData__destroy(rov_comm__msg__EmbeddedData * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rov_comm__msg__EmbeddedData__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rov_comm__msg__EmbeddedData__Sequence__init(rov_comm__msg__EmbeddedData__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__EmbeddedData * data = NULL;

  if (size) {
    data = (rov_comm__msg__EmbeddedData *)allocator.zero_allocate(size, sizeof(rov_comm__msg__EmbeddedData), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rov_comm__msg__EmbeddedData__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rov_comm__msg__EmbeddedData__fini(&data[i - 1]);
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
rov_comm__msg__EmbeddedData__Sequence__fini(rov_comm__msg__EmbeddedData__Sequence * array)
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
      rov_comm__msg__EmbeddedData__fini(&array->data[i]);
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

rov_comm__msg__EmbeddedData__Sequence *
rov_comm__msg__EmbeddedData__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__EmbeddedData__Sequence * array = (rov_comm__msg__EmbeddedData__Sequence *)allocator.allocate(sizeof(rov_comm__msg__EmbeddedData__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rov_comm__msg__EmbeddedData__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rov_comm__msg__EmbeddedData__Sequence__destroy(rov_comm__msg__EmbeddedData__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rov_comm__msg__EmbeddedData__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rov_comm__msg__EmbeddedData__Sequence__are_equal(const rov_comm__msg__EmbeddedData__Sequence * lhs, const rov_comm__msg__EmbeddedData__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rov_comm__msg__EmbeddedData__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rov_comm__msg__EmbeddedData__Sequence__copy(
  const rov_comm__msg__EmbeddedData__Sequence * input,
  rov_comm__msg__EmbeddedData__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rov_comm__msg__EmbeddedData);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rov_comm__msg__EmbeddedData * data =
      (rov_comm__msg__EmbeddedData *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rov_comm__msg__EmbeddedData__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rov_comm__msg__EmbeddedData__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rov_comm__msg__EmbeddedData__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
