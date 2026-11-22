"""
vision.launch.py
================
Launch Vision Node ROV.

CARA PAKAI:
  export ROV_ID=1
  ros2 launch cam_publisher vision.launch.py

  # Override device kamera:
  ros2 launch cam_publisher vision.launch.py cam1_device:=0 cam2_device:=2
"""

import os
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, LogInfo
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node


def generate_launch_description():

    default_rov_id = os.environ.get("ROV_ID", "1")

    rov_id_arg = DeclareLaunchArgument("rov_id", default_value=default_rov_id)
    rov_id     = LaunchConfiguration("rov_id")

    shared_env = {
        "RMW_IMPLEMENTATION": "rmw_cyclonedds_cpp",
        "ROS_DOMAIN_ID":      os.environ.get("ROS_DOMAIN_ID", "26"),
    }

    cam_publisher = Node(
        package="rov_vision",
        executable="cam_publisher",
        name="cam_publisher",
        output="screen",
        emulate_tty=True,
        additional_env=shared_env,
        parameters=[{"rov_id": rov_id}],
    )

    return LaunchDescription([
        rov_id_arg,
        LogInfo(msg=["[VISION LAUNCH] ROV ID = ", rov_id]),
        cam_publisher,
    ])
