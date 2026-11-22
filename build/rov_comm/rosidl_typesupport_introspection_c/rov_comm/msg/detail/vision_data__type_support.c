// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from rov_comm:msg/VisionData.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "rov_comm/msg/detail/vision_data__rosidl_typesupport_introspection_c.h"
#include "rov_comm/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "rov_comm/msg/detail/vision_data__functions.h"
#include "rov_comm/msg/detail/vision_data__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"

#ifdef __cplusplus
extern "C"
{
#endif

void rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  rov_comm__msg__VisionData__init(message_memory);
}

void rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_fini_function(void * message_memory)
{
  rov_comm__msg__VisionData__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_member_array[2] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(rov_comm__msg__VisionData, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "placeholder",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(rov_comm__msg__VisionData, placeholder),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_members = {
  "rov_comm__msg",  // message namespace
  "VisionData",  // message name
  2,  // number of fields
  sizeof(rov_comm__msg__VisionData),
  rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_member_array,  // message members
  rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_init_function,  // function to initialize message memory (memory has to be allocated)
  rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_type_support_handle = {
  0,
  &rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_rov_comm
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, rov_comm, msg, VisionData)() {
  rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  if (!rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_type_support_handle.typesupport_identifier) {
    rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &rov_comm__msg__VisionData__rosidl_typesupport_introspection_c__VisionData_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
