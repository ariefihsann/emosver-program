// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from rov_comm:msg/BaseCommand.idl
// generated code does not contain a copyright notice
#include "rov_comm/msg/detail/base_command__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"

bool
rov_comm__msg__BaseCommand__init(rov_comm__msg__BaseCommand * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    rov_comm__msg__BaseCommand__fini(msg);
    return false;
  }
  // target_pixhawk
  // e_stop
  // cmd_forward
  // cmd_lateral
  // cmd_throttle
  // thruster
  // cmd_yaw
  // cmd_pitch
  // cmd_roll
  // mode
  // state
  // arming
  // mission_state
  // left_x
  // left_y
  // right_x
  // right_y
  // l2
  // r2
  // dpad_x
  // dpad_y
  // cross
  // circle
  // triangle
  // square
  // l1
  // r1
  // l2_btn
  // r2_btn
  // select
  // start
  // l3
  // r3
  // home
  // controller_handler
  // gripper
  return true;
}

void
rov_comm__msg__BaseCommand__fini(rov_comm__msg__BaseCommand * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // target_pixhawk
  // e_stop
  // cmd_forward
  // cmd_lateral
  // cmd_throttle
  // thruster
  // cmd_yaw
  // cmd_pitch
  // cmd_roll
  // mode
  // state
  // arming
  // mission_state
  // left_x
  // left_y
  // right_x
  // right_y
  // l2
  // r2
  // dpad_x
  // dpad_y
  // cross
  // circle
  // triangle
  // square
  // l1
  // r1
  // l2_btn
  // r2_btn
  // select
  // start
  // l3
  // r3
  // home
  // controller_handler
  // gripper
}

bool
rov_comm__msg__BaseCommand__are_equal(const rov_comm__msg__BaseCommand * lhs, const rov_comm__msg__BaseCommand * rhs)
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
  // target_pixhawk
  if (lhs->target_pixhawk != rhs->target_pixhawk) {
    return false;
  }
  // e_stop
  if (lhs->e_stop != rhs->e_stop) {
    return false;
  }
  // cmd_forward
  if (lhs->cmd_forward != rhs->cmd_forward) {
    return false;
  }
  // cmd_lateral
  if (lhs->cmd_lateral != rhs->cmd_lateral) {
    return false;
  }
  // cmd_throttle
  if (lhs->cmd_throttle != rhs->cmd_throttle) {
    return false;
  }
  // thruster
  for (size_t i = 0; i < 6; ++i) {
    if (lhs->thruster[i] != rhs->thruster[i]) {
      return false;
    }
  }
  // cmd_yaw
  if (lhs->cmd_yaw != rhs->cmd_yaw) {
    return false;
  }
  // cmd_pitch
  if (lhs->cmd_pitch != rhs->cmd_pitch) {
    return false;
  }
  // cmd_roll
  if (lhs->cmd_roll != rhs->cmd_roll) {
    return false;
  }
  // mode
  if (lhs->mode != rhs->mode) {
    return false;
  }
  // state
  if (lhs->state != rhs->state) {
    return false;
  }
  // arming
  if (lhs->arming != rhs->arming) {
    return false;
  }
  // mission_state
  if (lhs->mission_state != rhs->mission_state) {
    return false;
  }
  // left_x
  if (lhs->left_x != rhs->left_x) {
    return false;
  }
  // left_y
  if (lhs->left_y != rhs->left_y) {
    return false;
  }
  // right_x
  if (lhs->right_x != rhs->right_x) {
    return false;
  }
  // right_y
  if (lhs->right_y != rhs->right_y) {
    return false;
  }
  // l2
  if (lhs->l2 != rhs->l2) {
    return false;
  }
  // r2
  if (lhs->r2 != rhs->r2) {
    return false;
  }
  // dpad_x
  if (lhs->dpad_x != rhs->dpad_x) {
    return false;
  }
  // dpad_y
  if (lhs->dpad_y != rhs->dpad_y) {
    return false;
  }
  // cross
  if (lhs->cross != rhs->cross) {
    return false;
  }
  // circle
  if (lhs->circle != rhs->circle) {
    return false;
  }
  // triangle
  if (lhs->triangle != rhs->triangle) {
    return false;
  }
  // square
  if (lhs->square != rhs->square) {
    return false;
  }
  // l1
  if (lhs->l1 != rhs->l1) {
    return false;
  }
  // r1
  if (lhs->r1 != rhs->r1) {
    return false;
  }
  // l2_btn
  if (lhs->l2_btn != rhs->l2_btn) {
    return false;
  }
  // r2_btn
  if (lhs->r2_btn != rhs->r2_btn) {
    return false;
  }
  // select
  if (lhs->select != rhs->select) {
    return false;
  }
  // start
  if (lhs->start != rhs->start) {
    return false;
  }
  // l3
  if (lhs->l3 != rhs->l3) {
    return false;
  }
  // r3
  if (lhs->r3 != rhs->r3) {
    return false;
  }
  // home
  if (lhs->home != rhs->home) {
    return false;
  }
  // controller_handler
  if (lhs->controller_handler != rhs->controller_handler) {
    return false;
  }
  // gripper
  for (size_t i = 0; i < 2; ++i) {
    if (lhs->gripper[i] != rhs->gripper[i]) {
      return false;
    }
  }
  return true;
}

bool
rov_comm__msg__BaseCommand__copy(
  const rov_comm__msg__BaseCommand * input,
  rov_comm__msg__BaseCommand * output)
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
  // target_pixhawk
  output->target_pixhawk = input->target_pixhawk;
  // e_stop
  output->e_stop = input->e_stop;
  // cmd_forward
  output->cmd_forward = input->cmd_forward;
  // cmd_lateral
  output->cmd_lateral = input->cmd_lateral;
  // cmd_throttle
  output->cmd_throttle = input->cmd_throttle;
  // thruster
  for (size_t i = 0; i < 6; ++i) {
    output->thruster[i] = input->thruster[i];
  }
  // cmd_yaw
  output->cmd_yaw = input->cmd_yaw;
  // cmd_pitch
  output->cmd_pitch = input->cmd_pitch;
  // cmd_roll
  output->cmd_roll = input->cmd_roll;
  // mode
  output->mode = input->mode;
  // state
  output->state = input->state;
  // arming
  output->arming = input->arming;
  // mission_state
  output->mission_state = input->mission_state;
  // left_x
  output->left_x = input->left_x;
  // left_y
  output->left_y = input->left_y;
  // right_x
  output->right_x = input->right_x;
  // right_y
  output->right_y = input->right_y;
  // l2
  output->l2 = input->l2;
  // r2
  output->r2 = input->r2;
  // dpad_x
  output->dpad_x = input->dpad_x;
  // dpad_y
  output->dpad_y = input->dpad_y;
  // cross
  output->cross = input->cross;
  // circle
  output->circle = input->circle;
  // triangle
  output->triangle = input->triangle;
  // square
  output->square = input->square;
  // l1
  output->l1 = input->l1;
  // r1
  output->r1 = input->r1;
  // l2_btn
  output->l2_btn = input->l2_btn;
  // r2_btn
  output->r2_btn = input->r2_btn;
  // select
  output->select = input->select;
  // start
  output->start = input->start;
  // l3
  output->l3 = input->l3;
  // r3
  output->r3 = input->r3;
  // home
  output->home = input->home;
  // controller_handler
  output->controller_handler = input->controller_handler;
  // gripper
  for (size_t i = 0; i < 2; ++i) {
    output->gripper[i] = input->gripper[i];
  }
  return true;
}

rov_comm__msg__BaseCommand *
rov_comm__msg__BaseCommand__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__BaseCommand * msg = (rov_comm__msg__BaseCommand *)allocator.allocate(sizeof(rov_comm__msg__BaseCommand), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(rov_comm__msg__BaseCommand));
  bool success = rov_comm__msg__BaseCommand__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
rov_comm__msg__BaseCommand__destroy(rov_comm__msg__BaseCommand * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    rov_comm__msg__BaseCommand__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
rov_comm__msg__BaseCommand__Sequence__init(rov_comm__msg__BaseCommand__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__BaseCommand * data = NULL;

  if (size) {
    data = (rov_comm__msg__BaseCommand *)allocator.zero_allocate(size, sizeof(rov_comm__msg__BaseCommand), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = rov_comm__msg__BaseCommand__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        rov_comm__msg__BaseCommand__fini(&data[i - 1]);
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
rov_comm__msg__BaseCommand__Sequence__fini(rov_comm__msg__BaseCommand__Sequence * array)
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
      rov_comm__msg__BaseCommand__fini(&array->data[i]);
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

rov_comm__msg__BaseCommand__Sequence *
rov_comm__msg__BaseCommand__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  rov_comm__msg__BaseCommand__Sequence * array = (rov_comm__msg__BaseCommand__Sequence *)allocator.allocate(sizeof(rov_comm__msg__BaseCommand__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = rov_comm__msg__BaseCommand__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
rov_comm__msg__BaseCommand__Sequence__destroy(rov_comm__msg__BaseCommand__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    rov_comm__msg__BaseCommand__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
rov_comm__msg__BaseCommand__Sequence__are_equal(const rov_comm__msg__BaseCommand__Sequence * lhs, const rov_comm__msg__BaseCommand__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!rov_comm__msg__BaseCommand__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
rov_comm__msg__BaseCommand__Sequence__copy(
  const rov_comm__msg__BaseCommand__Sequence * input,
  rov_comm__msg__BaseCommand__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(rov_comm__msg__BaseCommand);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    rov_comm__msg__BaseCommand * data =
      (rov_comm__msg__BaseCommand *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!rov_comm__msg__BaseCommand__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          rov_comm__msg__BaseCommand__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!rov_comm__msg__BaseCommand__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
