// generated from rosidl_generator_cpp/resource/rosidl_generator_cpp__visibility_control.hpp.in
// generated code does not contain a copyright notice

#ifndef ROV_COMM__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
#define ROV_COMM__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_

#ifdef __cplusplus
extern "C"
{
#endif

// This logic was borrowed (then namespaced) from the examples on the gcc wiki:
//     https://gcc.gnu.org/wiki/Visibility

#if defined _WIN32 || defined __CYGWIN__
  #ifdef __GNUC__
    #define ROSIDL_GENERATOR_CPP_EXPORT_rov_comm __attribute__ ((dllexport))
    #define ROSIDL_GENERATOR_CPP_IMPORT_rov_comm __attribute__ ((dllimport))
  #else
    #define ROSIDL_GENERATOR_CPP_EXPORT_rov_comm __declspec(dllexport)
    #define ROSIDL_GENERATOR_CPP_IMPORT_rov_comm __declspec(dllimport)
  #endif
  #ifdef ROSIDL_GENERATOR_CPP_BUILDING_DLL_rov_comm
    #define ROSIDL_GENERATOR_CPP_PUBLIC_rov_comm ROSIDL_GENERATOR_CPP_EXPORT_rov_comm
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_rov_comm ROSIDL_GENERATOR_CPP_IMPORT_rov_comm
  #endif
#else
  #define ROSIDL_GENERATOR_CPP_EXPORT_rov_comm __attribute__ ((visibility("default")))
  #define ROSIDL_GENERATOR_CPP_IMPORT_rov_comm
  #if __GNUC__ >= 4
    #define ROSIDL_GENERATOR_CPP_PUBLIC_rov_comm __attribute__ ((visibility("default")))
  #else
    #define ROSIDL_GENERATOR_CPP_PUBLIC_rov_comm
  #endif
#endif

#ifdef __cplusplus
}
#endif

#endif  // ROV_COMM__MSG__ROSIDL_GENERATOR_CPP__VISIBILITY_CONTROL_HPP_
