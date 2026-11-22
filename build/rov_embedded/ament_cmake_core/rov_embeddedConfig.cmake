# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_rov_embedded_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED rov_embedded_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(rov_embedded_FOUND FALSE)
  elseif(NOT rov_embedded_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(rov_embedded_FOUND FALSE)
  endif()
  return()
endif()
set(_rov_embedded_CONFIG_INCLUDED TRUE)

# output package information
if(NOT rov_embedded_FIND_QUIETLY)
  message(STATUS "Found rov_embedded: 0.0.0 (${rov_embedded_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'rov_embedded' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${rov_embedded_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(rov_embedded_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${rov_embedded_DIR}/${_extra}")
endforeach()
