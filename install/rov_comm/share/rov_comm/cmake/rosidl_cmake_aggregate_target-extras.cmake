# generated from rosidl_cmake/cmake/rosidl_cmake_aggregate_target-extras.cmake.in

# Create a convenience aggregate target rov_comm::rov_comm
# that links all generated interface targets, so downstream packages can use
# a single modern CMake target name instead of ${rov_comm_TARGETS}.
if(rov_comm_TARGETS AND NOT TARGET rov_comm::rov_comm)
  add_library(rov_comm::rov_comm INTERFACE IMPORTED)
  set_target_properties(rov_comm::rov_comm PROPERTIES
    INTERFACE_LINK_LIBRARIES "${rov_comm_TARGETS}")
endif()
