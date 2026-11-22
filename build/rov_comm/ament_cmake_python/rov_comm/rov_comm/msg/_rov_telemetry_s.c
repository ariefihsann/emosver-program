// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from rov_comm:msg/RovTelemetry.idl
// generated code does not contain a copyright notice
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <Python.h>
#include <stdbool.h>
#ifndef _WIN32
# pragma GCC diagnostic push
# pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "numpy/ndarrayobject.h"
#ifndef _WIN32
# pragma GCC diagnostic pop
#endif
#include "rosidl_runtime_c/visibility_control.h"
#include "rov_comm/msg/detail/rov_telemetry__struct.h"
#include "rov_comm/msg/detail/rov_telemetry__functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool rov_comm__msg__rov_telemetry__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[41];
    {
      char * class_name = NULL;
      char * module_name = NULL;
      {
        PyObject * class_attr = PyObject_GetAttrString(_pymsg, "__class__");
        if (class_attr) {
          PyObject * name_attr = PyObject_GetAttrString(class_attr, "__name__");
          if (name_attr) {
            class_name = (char *)PyUnicode_1BYTE_DATA(name_attr);
            Py_DECREF(name_attr);
          }
          PyObject * module_attr = PyObject_GetAttrString(class_attr, "__module__");
          if (module_attr) {
            module_name = (char *)PyUnicode_1BYTE_DATA(module_attr);
            Py_DECREF(module_attr);
          }
          Py_DECREF(class_attr);
        }
      }
      if (!class_name || !module_name) {
        return false;
      }
      snprintf(full_classname_dest, sizeof(full_classname_dest), "%s.%s", module_name, class_name);
    }
    assert(strncmp("rov_comm.msg._rov_telemetry.RovTelemetry", full_classname_dest, 40) == 0);
  }
  rov_comm__msg__RovTelemetry * ros_message = _ros_message;
  {  // header
    PyObject * field = PyObject_GetAttrString(_pymsg, "header");
    if (!field) {
      return false;
    }
    if (!std_msgs__msg__header__convert_from_py(field, &ros_message->header)) {
      Py_DECREF(field);
      return false;
    }
    Py_DECREF(field);
  }
  {  // pos_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "pos_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->pos_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // pos_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "pos_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->pos_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // pos_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "pos_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->pos_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // heading
    PyObject * field = PyObject_GetAttrString(_pymsg, "heading");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->heading = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // depth
    PyObject * field = PyObject_GetAttrString(_pymsg, "depth");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->depth = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // roll
    PyObject * field = PyObject_GetAttrString(_pymsg, "roll");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->roll = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // pitch
    PyObject * field = PyObject_GetAttrString(_pymsg, "pitch");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->pitch = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // battery_v
    PyObject * field = PyObject_GetAttrString(_pymsg, "battery_v");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->battery_v = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // battery_pct
    PyObject * field = PyObject_GetAttrString(_pymsg, "battery_pct");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->battery_pct = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // mission_state
    PyObject * field = PyObject_GetAttrString(_pymsg, "mission_state");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->mission_state = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // arm_status
    PyObject * field = PyObject_GetAttrString(_pymsg, "arm_status");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->arm_status = (Py_True == field);
    Py_DECREF(field);
  }
  {  // rs_pos_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_pos_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_pos_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_pos_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_pos_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_pos_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_pos_z
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_pos_z");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_pos_z = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_roll
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_roll");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_roll = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_pitch
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_pitch");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_pitch = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_yaw
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_yaw");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->rs_yaw = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // rs_valid
    PyObject * field = PyObject_GetAttrString(_pymsg, "rs_valid");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->rs_valid = (Py_True == field);
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * rov_comm__msg__rov_telemetry__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of RovTelemetry */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("rov_comm.msg._rov_telemetry");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "RovTelemetry");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  rov_comm__msg__RovTelemetry * ros_message = (rov_comm__msg__RovTelemetry *)raw_ros_message;
  {  // header
    PyObject * field = NULL;
    field = std_msgs__msg__header__convert_to_py(&ros_message->header);
    if (!field) {
      return NULL;
    }
    {
      int rc = PyObject_SetAttrString(_pymessage, "header", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pos_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->pos_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pos_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pos_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->pos_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pos_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pos_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->pos_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pos_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // heading
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->heading);
    {
      int rc = PyObject_SetAttrString(_pymessage, "heading", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // depth
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->depth);
    {
      int rc = PyObject_SetAttrString(_pymessage, "depth", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // roll
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->roll);
    {
      int rc = PyObject_SetAttrString(_pymessage, "roll", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // pitch
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->pitch);
    {
      int rc = PyObject_SetAttrString(_pymessage, "pitch", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // battery_v
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->battery_v);
    {
      int rc = PyObject_SetAttrString(_pymessage, "battery_v", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // battery_pct
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->battery_pct);
    {
      int rc = PyObject_SetAttrString(_pymessage, "battery_pct", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // mission_state
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->mission_state);
    {
      int rc = PyObject_SetAttrString(_pymessage, "mission_state", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // arm_status
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->arm_status ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "arm_status", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_pos_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_pos_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_pos_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_pos_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_pos_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_pos_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_pos_z
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_pos_z);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_pos_z", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_roll
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_roll);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_roll", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_pitch
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_pitch);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_pitch", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_yaw
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->rs_yaw);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_yaw", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // rs_valid
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->rs_valid ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "rs_valid", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
