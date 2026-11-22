# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_rov_comm_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED rov_comm_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(rov_comm_FOUND FALSE)
  elseif(NOT rov_comm_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(rov_comm_FOUND FALSE)
  endif()
  return()
endif()
set(_rov_comm_CONFIG_INCLUDED TRUE)

# output package information
if(NOT rov_comm_FIND_QUIETLY)
  message(STATUS "Found rov_comm: 1.0.0 (${rov_comm_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'rov_comm' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${rov_comm_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(rov_comm_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "rosidl_cmake-extras.cmake;ament_cmake_export_dependencies-extras.cmake;ament_cmake_export_include_directories-extras.cmake;ament_cmake_export_libraries-extras.cmake;ament_cmake_export_targets-extras.cmake;rosidl_cmake_export_typesupport_targets-extras.cmake;rosidl_cmake_export_typesupport_libraries-extras.cmake;rosidl_cmake_aggregate_target-extras.cmake")
foreach(_extra ${_extras})
  include("${rov_comm_DIR}/${_extra}")
endforeach()
