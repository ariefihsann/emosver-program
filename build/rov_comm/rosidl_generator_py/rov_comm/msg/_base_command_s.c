// generated from rosidl_generator_py/resource/_idl_support.c.em
// with input from rov_comm:msg/BaseCommand.idl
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
#include "rov_comm/msg/detail/base_command__struct.h"
#include "rov_comm/msg/detail/base_command__functions.h"

#include "rosidl_runtime_c/primitives_sequence.h"
#include "rosidl_runtime_c/primitives_sequence_functions.h"

ROSIDL_GENERATOR_C_IMPORT
bool std_msgs__msg__header__convert_from_py(PyObject * _pymsg, void * _ros_message);
ROSIDL_GENERATOR_C_IMPORT
PyObject * std_msgs__msg__header__convert_to_py(void * raw_ros_message);

ROSIDL_GENERATOR_C_EXPORT
bool rov_comm__msg__base_command__convert_from_py(PyObject * _pymsg, void * _ros_message)
{
  // check that the passed message is of the expected Python class
  {
    char full_classname_dest[39];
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
    assert(strncmp("rov_comm.msg._base_command.BaseCommand", full_classname_dest, 38) == 0);
  }
  rov_comm__msg__BaseCommand * ros_message = _ros_message;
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
  {  // target_pixhawk
    PyObject * field = PyObject_GetAttrString(_pymsg, "target_pixhawk");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->target_pixhawk = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // e_stop
    PyObject * field = PyObject_GetAttrString(_pymsg, "e_stop");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->e_stop = (Py_True == field);
    Py_DECREF(field);
  }
  {  // cmd_forward
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_forward");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_forward = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cmd_lateral
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_lateral");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_lateral = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cmd_throttle
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_throttle");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_throttle = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // thruster
    PyObject * field = PyObject_GetAttrString(_pymsg, "thruster");
    if (!field) {
      return false;
    }
    {
      // TODO(dirk-thomas) use a better way to check the type before casting
      assert(field->ob_type != NULL);
      assert(field->ob_type->tp_name != NULL);
      assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
      PyArrayObject * seq_field = (PyArrayObject *)field;
      Py_INCREF(seq_field);
      assert(PyArray_NDIM(seq_field) == 1);
      assert(PyArray_TYPE(seq_field) == NPY_FLOAT32);
      Py_ssize_t size = 6;
      float * dest = ros_message->thruster;
      for (Py_ssize_t i = 0; i < size; ++i) {
        float tmp = *(npy_float32 *)PyArray_GETPTR1(seq_field, i);
        memcpy(&dest[i], &tmp, sizeof(float));
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }
  {  // cmd_yaw
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_yaw");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_yaw = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cmd_pitch
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_pitch");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_pitch = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cmd_roll
    PyObject * field = PyObject_GetAttrString(_pymsg, "cmd_roll");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->cmd_roll = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // mode
    PyObject * field = PyObject_GetAttrString(_pymsg, "mode");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->mode = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // state
    PyObject * field = PyObject_GetAttrString(_pymsg, "state");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->state = (int32_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // arming
    PyObject * field = PyObject_GetAttrString(_pymsg, "arming");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->arming = (int32_t)PyLong_AsLong(field);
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
  {  // left_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "left_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->left_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // left_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "left_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->left_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // right_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "right_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->right_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // right_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "right_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->right_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // l2
    PyObject * field = PyObject_GetAttrString(_pymsg, "l2");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->l2 = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // r2
    PyObject * field = PyObject_GetAttrString(_pymsg, "r2");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->r2 = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dpad_x
    PyObject * field = PyObject_GetAttrString(_pymsg, "dpad_x");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dpad_x = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // dpad_y
    PyObject * field = PyObject_GetAttrString(_pymsg, "dpad_y");
    if (!field) {
      return false;
    }
    assert(PyFloat_Check(field));
    ros_message->dpad_y = (float)PyFloat_AS_DOUBLE(field);
    Py_DECREF(field);
  }
  {  // cross
    PyObject * field = PyObject_GetAttrString(_pymsg, "cross");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->cross = (Py_True == field);
    Py_DECREF(field);
  }
  {  // circle
    PyObject * field = PyObject_GetAttrString(_pymsg, "circle");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->circle = (Py_True == field);
    Py_DECREF(field);
  }
  {  // triangle
    PyObject * field = PyObject_GetAttrString(_pymsg, "triangle");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->triangle = (Py_True == field);
    Py_DECREF(field);
  }
  {  // square
    PyObject * field = PyObject_GetAttrString(_pymsg, "square");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->square = (Py_True == field);
    Py_DECREF(field);
  }
  {  // l1
    PyObject * field = PyObject_GetAttrString(_pymsg, "l1");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->l1 = (Py_True == field);
    Py_DECREF(field);
  }
  {  // r1
    PyObject * field = PyObject_GetAttrString(_pymsg, "r1");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->r1 = (Py_True == field);
    Py_DECREF(field);
  }
  {  // l2_btn
    PyObject * field = PyObject_GetAttrString(_pymsg, "l2_btn");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->l2_btn = (Py_True == field);
    Py_DECREF(field);
  }
  {  // r2_btn
    PyObject * field = PyObject_GetAttrString(_pymsg, "r2_btn");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->r2_btn = (Py_True == field);
    Py_DECREF(field);
  }
  {  // select
    PyObject * field = PyObject_GetAttrString(_pymsg, "select");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->select = (Py_True == field);
    Py_DECREF(field);
  }
  {  // start
    PyObject * field = PyObject_GetAttrString(_pymsg, "start");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->start = (Py_True == field);
    Py_DECREF(field);
  }
  {  // l3
    PyObject * field = PyObject_GetAttrString(_pymsg, "l3");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->l3 = (Py_True == field);
    Py_DECREF(field);
  }
  {  // r3
    PyObject * field = PyObject_GetAttrString(_pymsg, "r3");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->r3 = (Py_True == field);
    Py_DECREF(field);
  }
  {  // home
    PyObject * field = PyObject_GetAttrString(_pymsg, "home");
    if (!field) {
      return false;
    }
    assert(PyBool_Check(field));
    ros_message->home = (Py_True == field);
    Py_DECREF(field);
  }
  {  // controller_handler
    PyObject * field = PyObject_GetAttrString(_pymsg, "controller_handler");
    if (!field) {
      return false;
    }
    assert(PyLong_Check(field));
    ros_message->controller_handler = (int8_t)PyLong_AsLong(field);
    Py_DECREF(field);
  }
  {  // gripper
    PyObject * field = PyObject_GetAttrString(_pymsg, "gripper");
    if (!field) {
      return false;
    }
    {
      // TODO(dirk-thomas) use a better way to check the type before casting
      assert(field->ob_type != NULL);
      assert(field->ob_type->tp_name != NULL);
      assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
      PyArrayObject * seq_field = (PyArrayObject *)field;
      Py_INCREF(seq_field);
      assert(PyArray_NDIM(seq_field) == 1);
      assert(PyArray_TYPE(seq_field) == NPY_FLOAT32);
      Py_ssize_t size = 2;
      float * dest = ros_message->gripper;
      for (Py_ssize_t i = 0; i < size; ++i) {
        float tmp = *(npy_float32 *)PyArray_GETPTR1(seq_field, i);
        memcpy(&dest[i], &tmp, sizeof(float));
      }
      Py_DECREF(seq_field);
    }
    Py_DECREF(field);
  }

  return true;
}

ROSIDL_GENERATOR_C_EXPORT
PyObject * rov_comm__msg__base_command__convert_to_py(void * raw_ros_message)
{
  /* NOTE(esteve): Call constructor of BaseCommand */
  PyObject * _pymessage = NULL;
  {
    PyObject * pymessage_module = PyImport_ImportModule("rov_comm.msg._base_command");
    assert(pymessage_module);
    PyObject * pymessage_class = PyObject_GetAttrString(pymessage_module, "BaseCommand");
    assert(pymessage_class);
    Py_DECREF(pymessage_module);
    _pymessage = PyObject_CallObject(pymessage_class, NULL);
    Py_DECREF(pymessage_class);
    if (!_pymessage) {
      return NULL;
    }
  }
  rov_comm__msg__BaseCommand * ros_message = (rov_comm__msg__BaseCommand *)raw_ros_message;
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
  {  // target_pixhawk
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->target_pixhawk);
    {
      int rc = PyObject_SetAttrString(_pymessage, "target_pixhawk", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // e_stop
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->e_stop ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "e_stop", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cmd_forward
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_forward);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_forward", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cmd_lateral
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_lateral);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_lateral", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cmd_throttle
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_throttle);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_throttle", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // thruster
    PyObject * field = NULL;
    field = PyObject_GetAttrString(_pymessage, "thruster");
    if (!field) {
      return NULL;
    }
    assert(field->ob_type != NULL);
    assert(field->ob_type->tp_name != NULL);
    assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
    PyArrayObject * seq_field = (PyArrayObject *)field;
    assert(PyArray_NDIM(seq_field) == 1);
    assert(PyArray_TYPE(seq_field) == NPY_FLOAT32);
    assert(sizeof(npy_float32) == sizeof(float));
    npy_float32 * dst = (npy_float32 *)PyArray_GETPTR1(seq_field, 0);
    float * src = &(ros_message->thruster[0]);
    memcpy(dst, src, 6 * sizeof(float));
    Py_DECREF(field);
  }
  {  // cmd_yaw
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_yaw);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_yaw", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cmd_pitch
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_pitch);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_pitch", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cmd_roll
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->cmd_roll);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cmd_roll", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // mode
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->mode);
    {
      int rc = PyObject_SetAttrString(_pymessage, "mode", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // state
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->state);
    {
      int rc = PyObject_SetAttrString(_pymessage, "state", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // arming
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->arming);
    {
      int rc = PyObject_SetAttrString(_pymessage, "arming", field);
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
  {  // left_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->left_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "left_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // left_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->left_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "left_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // right_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->right_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "right_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // right_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->right_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "right_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // l2
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->l2);
    {
      int rc = PyObject_SetAttrString(_pymessage, "l2", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // r2
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->r2);
    {
      int rc = PyObject_SetAttrString(_pymessage, "r2", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dpad_x
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dpad_x);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dpad_x", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // dpad_y
    PyObject * field = NULL;
    field = PyFloat_FromDouble(ros_message->dpad_y);
    {
      int rc = PyObject_SetAttrString(_pymessage, "dpad_y", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // cross
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->cross ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "cross", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // circle
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->circle ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "circle", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // triangle
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->triangle ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "triangle", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // square
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->square ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "square", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // l1
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->l1 ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "l1", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // r1
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->r1 ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "r1", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // l2_btn
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->l2_btn ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "l2_btn", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // r2_btn
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->r2_btn ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "r2_btn", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // select
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->select ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "select", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // start
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->start ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "start", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // l3
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->l3 ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "l3", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // r3
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->r3 ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "r3", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // home
    PyObject * field = NULL;
    field = PyBool_FromLong(ros_message->home ? 1 : 0);
    {
      int rc = PyObject_SetAttrString(_pymessage, "home", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // controller_handler
    PyObject * field = NULL;
    field = PyLong_FromLong(ros_message->controller_handler);
    {
      int rc = PyObject_SetAttrString(_pymessage, "controller_handler", field);
      Py_DECREF(field);
      if (rc) {
        return NULL;
      }
    }
  }
  {  // gripper
    PyObject * field = NULL;
    field = PyObject_GetAttrString(_pymessage, "gripper");
    if (!field) {
      return NULL;
    }
    assert(field->ob_type != NULL);
    assert(field->ob_type->tp_name != NULL);
    assert(strcmp(field->ob_type->tp_name, "numpy.ndarray") == 0);
    PyArrayObject * seq_field = (PyArrayObject *)field;
    assert(PyArray_NDIM(seq_field) == 1);
    assert(PyArray_TYPE(seq_field) == NPY_FLOAT32);
    assert(sizeof(npy_float32) == sizeof(float));
    npy_float32 * dst = (npy_float32 *)PyArray_GETPTR1(seq_field, 0);
    float * src = &(ros_message->gripper[0]);
    memcpy(dst, src, 2 * sizeof(float));
    Py_DECREF(field);
  }

  // ownership of _pymessage is transferred to the caller
  return _pymessage;
}
