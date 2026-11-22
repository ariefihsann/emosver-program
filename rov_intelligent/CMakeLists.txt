cmake_minimum_required(VERSION 3.8)
project(rov_intelligent)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED)        
find_package(nav_msgs REQUIRED)        
find_package(rov_comm REQUIRED)
find_package(mavros_msgs REQUIRED)        

# FIXED: Renamed target from 'rov_intelligent' to 'rov_intelligent_node'
add_executable(rov_intelligent_node
  src/main.cpp
  src/intelligent.cpp
  # src/broker.cpp
)

target_include_directories(rov_intelligent_node PRIVATE include)

ament_target_dependencies(rov_intelligent_node rclcpp std_msgs nav_msgs rov_comm mavros_msgs)


# FIXED: Target updated to 'rov_intelligent_node'
install(TARGETS rov_intelligent_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY include/ DESTINATION include/${PROJECT_NAME})
# install(
#   DIRECTORY launch
#   DESTINATION share/${PROJECT_NAME}
# )

ament_export_dependencies(rosidl_default_runtime)
ament_package()