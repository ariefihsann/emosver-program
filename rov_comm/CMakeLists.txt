cmake_minimum_required(VERSION 3.8)
project(rov_comm)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)        

# This generates the message targets, claiming the name "rov_comm"
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/RovTelemetry.msg"
  "msg/BaseCommand.msg"
  "msg/EmbeddedData.msg"
  "msg/VisionData.msg"
  DEPENDENCIES std_msgs
)

# FIXED: Renamed target from 'rov_comm' to 'rov_comm_node'
# add_executable(rov_comm_node
#   # src/main.cpp
#   # src/rov_comm.cpp
#   # src/broker.cpp
# )

# target_include_directories(rov_comm_node PRIVATE include)

# ament_target_dependencies(rov_comm_node rclcpp std_msgs)

# FIXED: Replaced the unknown command with the correct ROS 2 macro
# This links your executable to the custom messages generated above
# rosidl_target_interfaces(rov_comm_node ${PROJECT_NAME} "rosidl_typesupport_cpp")

# FIXED: Target updated to 'rov_comm_node'
# install(TARGETS rov_comm_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY include/ DESTINATION include/${PROJECT_NAME})
install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()