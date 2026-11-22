"""
rov.launch.py
=============

Menjalankan:
- rov_intelligent_node
- rov_vision_node

Cara pakai:
    export ROV_ID=1
    ros2 launch rov_intelligent rov.launch.py
    ros2 launch rov_comm rov_comm.py

atau

    ros2 launch rov_intelligent rov.launch.py rov_id:=2

atau

    ROV_ID=3 ros2 launch rov_intelligent rov.launch.py
"""

import os

from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, LogInfo
# from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch.actions import ExecuteProcess
from launch.substitutions import LaunchConfiguration, PythonExpression

from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from ament_index_python.packages import get_package_share_directory

from launch.actions import SetEnvironmentVariable

from launch.actions import TimerAction

def generate_launch_description():
    pixhawk1_port = "/dev/serial/by-id/usb-ArduPilot_fmuv3_2C0041001651333138343030-if00"
    pixhawk2_port = "/dev/serial/by-id/usb-ArduPilot_fmuv3_3C001A001251333138343030-if00"
    # ------------------------------------------------------------
    # ROV ID
    # ------------------------------------------------------------
    default_rov_id = os.environ.get("ROV_ID", "1")

    rov_id_arg = DeclareLaunchArgument(
        "rov_id",
        default_value=default_rov_id,
        description="ROV ID"
    )

    rov_id = LaunchConfiguration("rov_id")

    # namespace = /rov1, /rov2, dst.
    # namespace = ["rov", rov_id]
    namespace = PythonExpression(["'rov' + '", rov_id, "'"])

    # ------------------------------------------------------------
    # Shared Environment
    # ------------------------------------------------------------
    shared_env = {
        "RMW_IMPLEMENTATION": "rmw_cyclonedds_cpp",
        # "RMW_IMPLEMENTATION": "rmw_fastrtps_cpp",
        "ROS_DOMAIN_ID": os.environ.get("ROS_DOMAIN_ID", "26"),
    }

    # set_ros_env = [
    # SetEnvironmentVariable(
    #     name="RMW_IMPLEMENTATION",
    #     value="rmw_cyclonedds_cpp"
    # ),
    # SetEnvironmentVariable(
    #     name="ROS_DOMAIN_ID",
    #     value=os.environ.get("ROS_DOMAIN_ID", "26")
    # ),
    # ]

    rov_pixhawk1 = ExecuteProcess(
            cmd=[
                'mavproxy.py',
                f'--master={pixhawk1_port}', #ttyUSB0 #ttyACM0
                '--baudrate', '921600', #57600, 115200, 921600
                '--streamrate', '50',
                '--out', 'udp:127.0.0.1:14540', #mavros
                '--out', 'udp:127.0.0.1:14550', #Qground_Control_NUC
                # '--out', 'udpbcast:192.168.1.103:14550', #Qground_Control_ssh
                # '--out', 'udpbcast:192.168.1.107:14550', #Qground_Control_ssh
                '--out', 'udpbcast:192.168.1.110:14550', #Qground_Control_ssh
                '--out', 'udpbcast:192.168.1.113:14550', #Qground_Control_ssh
                '--out', 'udpbcast:10.117.255.93:14550', #Qground_Control_ssh
                '--out', 'udpbcast:10.143.66.93:14550', #Qground_Control_ssh 10.143.66.93
                '--out', 'udpbcast:200.12.26.102:14550', #Qground_Control_ssh 10.143.66.93
            ],
            name='mavproxy1',
            prefix='xterm -hold -title "MAVProxy1" -e',
            output='screen'
        )

    rov_mavros1 = Node(
            package='mavros',
            executable='mavros_node',
            namespace="rov1/pixhawk1",
            prefix='xterm -hold -title "MAVROS1 Bridge" -e',
            output='screen',
            parameters=[
                {'fcu_url': 'udp://127.0.0.1:14540@'},
                {'system_id': 255},      # match whatever SYSID_MYGCS shows in QGC's parameter list
                {'component_id': 191},   # MAV_COMP_ID_ONBOARD_COMPUTER
                {'target_system_id': 1},
                {'target_component_id': 1},
            ]
        )

    rov_pixhawk2 = ExecuteProcess(
            cmd=[
                'mavproxy.py',
                f'--master={pixhawk2_port}', #ttyUSB0 #ttyACM0
                '--baudrate', '921600', #57600, 115200, 921600
                '--streamrate', '50',
                '--out', 'udp:127.0.0.1:14545', #mavros
                '--out', 'udp:127.0.0.1:14555', #Qground_Control_NUC
                # '--out', 'udpbcast:192.168.1.103:14555', #Qground_Control_ssh
                # '--out', 'udpbcast:192.168.1.107:14555', #Qground_Control_ssh
                '--out', 'udpbcast:192.168.1.113:14555', #Qground_Control_ssh
                '--out', 'udpbcast:192.168.1.110:14555', #Qground_Control_ssh
                '--out', 'udpbcast:10.117.255.93:14555', #Qground_Control_ssh
                '--out', 'udpbcast:200.12.26.102:14555', #Qground_Control_ssh
            ],
            name='mavproxy2',
            prefix='xterm -hold -title "MAVProxy2" -e',
            output='screen'
        )

    rov_mavros2 = Node(
            package='mavros',
            executable='mavros_node',
            namespace="rov1/pixhawk2",
            prefix='xterm -hold -title "MAVROS2 Bridge" -e',
            output='screen',
            parameters=[
                {'fcu_url': 'udp://127.0.0.1:14545@'},
                {'system_id': 255},      # match whatever SYSID_MYGCS shows in QGC's parameter list
                {'component_id': 191},   # MAV_COMP_ID_ONBOARD_COMPUTER
                {'target_system_id': 3},
                {'target_component_id': 1},
                # {'stream_rate': 50},
            ]
        )

    rov1_intelligent = Node(
            package="rov_intelligent",
            executable="rov_intelligent_node",
            namespace="rov1",
            name="rov_intelligent",
            output="screen",
            emulate_tty=True,
            prefix="xterm -e",
            additional_env=shared_env,
            parameters=[
                {
                    "rov_id": 1
                }
            ],
        )


    # rov1_vision = Node(
    #         package="rov_vision",
    #         executable="rov_vision_node",
    #         namespace="rov1",
    #         name="rov_vision",
    #         output="screen",
    #         emulate_tty=True,
    #         prefix="xterm -e",
    #         additional_env=shared_env,
    #         parameters=[
    #             {
    #                 "rov_id": 1
    #             }
    #         ],
    #     )


    # rov2_intelligent = Node(
    #         package="rov_intelligent",
    #         executable="rov_intelligent_node",
    #         namespace="rov2",
    #         name="rov_intelligent",
    #         output="screen",
    #         emulate_tty=True,
    #         prefix="xterm -e",
    #         additional_env=shared_env,
    #         parameters=[
    #             {
    #                 "rov_id": 2
    #             }
    #         ],
    #     )


    # rov2_vision = Node(
    #         package="rov_vision",
    #         executable="rov_vision_node",
    #         namespace="rov2",
    #         name="rov_vision",
    #         output="screen",
    #         emulate_tty=True,
    #         prefix="xterm -e",
    #         additional_env=shared_env,
    #         parameters=[
    #             {
    #                 "rov_id": 2
    #             }
    #         ],
    #     )

    rov_intelligent = Node(
        package="rov_intelligent",
        executable="rov_intelligent_node",
        namespace=namespace,
        name="rov_intelligent",
        output="screen",
        emulate_tty=True,
        prefix="xterm -e",
        additional_env=shared_env,
        parameters=[
            {
                "rov_id": rov_id
            }
        ],
    )

    rov_vision = Node(
        package="rov_vision",
        executable="rov_vision_node",
        namespace=namespace,
        name="rov_vision",
        output="screen",
        emulate_tty=True,
        prefix="xterm -e",
        additional_env=shared_env,
        parameters=[
            {
                "rov_id": rov_id
            }
        ],
    )   

    rov_embedded = Node(
        package="rov_embedded",
        executable="rov_embedded_node",
        namespace=namespace,
        name="rov_embedded",
        output="screen",
        emulate_tty=True,
        prefix="xterm -e",
        additional_env=shared_env,
        parameters=[
            {
                "rov_id": rov_id
            }
        ],
    )  

    rov_strategy = Node(
        package="rov_strategy",
        executable="rov_strategy_node",
        namespace=namespace,
        name="rov_strategy",
        output="screen",
        emulate_tty=True,
        prefix="xterm -e",
        additional_env=shared_env,
        parameters=[
            {
                "rov_id": rov_id
            }
        ],
    )  

    # ------------------------------------------------------------
    # Realsense T265
    # ------------------------------------------------------------
    realsense_launch_dir = get_package_share_directory('realsense2_camera')

    # ------------------------------------------------------------
    # Realsense T265 (merged, full default param set from rs_launch.py)
    # ------------------------------------------------------------
    rov_realsense = Node(
        package='realsense2_camera',
        namespace='camera',
        name='camera',
        executable='realsense2_camera_node',
        respawn=True,
        parameters=[{
            'serial_no': '',
            'usb_port_id': '',
            'device_type': 't265',
            'config_file': '',
            'unite_imu_method': 0,
            'json_file_path': '',
            'depth_module.profile': '0,0,0',
            'enable_depth': True,
            'rgb_camera.profile': '0,0,0',
            'enable_color': True,
            'enable_infra1': False,
            'enable_infra2': False,
            'infra_rgb': False,
            'tracking_module.profile': '0,0,0',
            'enable_fisheye1': True,
            'enable_fisheye2': True,
            'enable_confidence': True,
            'gyro_fps': 0,
            'accel_fps': 0,
            'enable_gyro': False,
            'enable_accel': False,
            'enable_pose': True,
            'pose_fps': 200,
            'pointcloud.enable': False,
            'pointcloud.stream_filter': 2,
            'pointcloud.stream_index_filter': 0,
            'enable_sync': False,
            'align_depth.enable': False,
            'colorizer.enable': False,
            'clip_distance': -2.0,
            'linear_accel_cov': 0.01,
            'initial_reset': False,
            'allow_no_texture_points': False,
            'ordered_pc': False,
            'calib_odom_file': '',
            'topic_odom_in': '',
            'tf_publish_rate': 0.0,
            'diagnostics_period': 0.0,
            'decimation_filter.enable': False,
            'rosbag_filename': '',
            'depth_module.exposure.1': 7500,
            'depth_module.gain.1': 16,
            'depth_module.exposure.2': 1,
            'depth_module.gain.2': 16,
            'wait_for_device_timeout': -1.0,
            'reconnect_timeout': 6.0,
        }],
        output='screen',
        arguments=['--ros-args', '--log-level', 'info'],
        emulate_tty=True,
        prefix='xterm -hold -title "RealSense T265" -e',
        additional_env=shared_env,
    )

    rov_realsense_delayed = TimerAction(
        period=8.0,  # seconds after launch start; tune as needed
        actions=[rov_realsense],
    )

    # ------------------------------------------------------------
    # Launch
    # ------------------------------------------------------------
    return LaunchDescription([

        rov_id_arg,

        # SetEnvironmentVariable(
        #     name="RMW_IMPLEMENTATION",
        #     value="rmw_cyclonedds_cpp"
        # ),

        # SetEnvironmentVariable(
        #     name="ROS_DOMAIN_ID",
        #     value=os.environ.get("ROS_DOMAIN_ID", "26")
        # ),

        LogInfo(msg=["==================================="]),
        LogInfo(msg=[" Namespace   : /rov", rov_id]),
        LogInfo(msg=[" ROV ID      : ", rov_id]),
        LogInfo(msg=[" DOMAIN ID   : ", shared_env["ROS_DOMAIN_ID"]]),
        LogInfo(msg=[" RMW         : ", shared_env["RMW_IMPLEMENTATION"]]),
        LogInfo(msg=["==================================="]),

        rov_pixhawk1,
        rov_pixhawk2,
        rov_mavros1,
        rov_mavros2,
        # rov1_intelligent,
        # rov1_vision,
        # rov2_intelligent,
        # rov2_vision,
        rov_intelligent,
        rov_vision,
        # rov_embedded,
        # rov_strategy,
        # rov_realsense,
    ])