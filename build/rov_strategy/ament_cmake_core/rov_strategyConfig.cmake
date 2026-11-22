# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_rov_strategy_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED rov_strategy_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(rov_strategy_FOUND FALSE)
  elseif(NOT rov_strategy_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(rov_strategy_FOUND FALSE)
  endif()
  return()
endif()
set(_rov_strategy_CONFIG_INCLUDED TRUE)

# output package information
if(NOT rov_strategy_FIND_QUIETLY)
  message(STATUS "Found rov_strategy: 0.0.0 (${rov_strategy_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'rov_strategy' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${rov_strategy_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(rov_strategy_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${rov_strategy_DIR}/${_extra}")
endforeach()
