cmake_minimum_required(VERSION 3.8)
project(rov_vision)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -O2)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt5 (untuk cam_receiver.hpp yang dipakai di GUI)
set(CMAKE_AUTOMOC ON)
find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets)

# ROS2
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rov_comm REQUIRED)

# OpenCV
find_package(OpenCV REQUIRED)

add_executable(rov_vision_node
  src/rov_vision/main.cpp
  src/rov_vision/rov_vision.cpp
)

target_include_directories(rov_vision_node PRIVATE
  include
  ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(rov_vision_node
  ${OpenCV_LIBS}
  Qt5::Core
  Qt5::Gui
)

ament_target_dependencies(rov_vision_node
  rclcpp
  sensor_msgs
  rov_comm
)

install(TARGETS rov_vision_node DESTINATION lib/${PROJECT_NAME})
install(DIRECTORY include/ DESTINATION include/${PROJECT_NAME})
install(DIRECTORY launch/ DESTINATION share/${PROJECT_NAME}/launch)

ament_package()
