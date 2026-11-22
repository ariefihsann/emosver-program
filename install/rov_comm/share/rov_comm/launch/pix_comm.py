from launch import LaunchDescription
from launch.actions import ExecuteProcess, SetEnvironmentVariable
from launch_ros.actions import Node


def generate_launch_description():
    # pixhawk1_port = "/dev/serial/by-id/usb-ArduPilot_fmuv3_2C0041001651333138343030-if00"
    # pixhawk2_port = "/dev/serial/by-id/usb-Silicon_Labs_CP2102_USB_to_UART_Bridge_Controller_0001-if00-port0"

    return LaunchDescription([
        # ExecuteProcess(
        #     cmd=[
        #         'mavproxy.py',
        #         f'--master={pixhawk1_port}', #ttyUSB0 #ttyACM0
        #         '--baudrate', '115200', #57600
        #         '--out', 'udp:127.0.0.1:14540', #mavros
        #         '--out', 'udp:127.0.0.1:14550', #Qground_Control_NUC
        #         '--out', 'udpbcast:192.168.1.103:14550' #Qground_Control_ssh
        #     ],
        #     name='mavproxy1',
        #     prefix='xterm -hold -title "MAVProxy1" -e',
        #     output='screen'
        # ),
        # ExecuteProcess(
        #     cmd=[
        #         'mavproxy.py',
        #         f'--master={pixhawk2_port}', #ttyUSB0 #ttyACM0
        #         '--baudrate', '115200', #57600
        #         '--out', 'udp:127.0.0.1:14545', #mavros
        #         '--out', 'udp:127.0.0.1:14555', #Qground_Control_NUC
        #         '--out', 'udpbcast:192.168.1.103:14555' #Qground_Control_ssh
        #     ],
        #     name='mavproxy2',
        #     prefix='xterm -hold -title "MAVProxy2" -e',
        #     output='screen'
        # ),

        # ==========================================================
        # MAVROS PIXHAWK 1
        # ==========================================================
        Node(
            package='mavros',
            executable='mavros_node',
            prefix='xterm -hold -title "MAVROS1 Bridge" -e',
            output='screen',
            parameters=[
                {'fcu_url': 'udp://192.168.1.107:14550@'},
                {'system_id': 255},      # match whatever SYSID_MYGCS shows in QGC's parameter list
                {'component_id': 191},   # MAV_COMP_ID_ONBOARD_COMPUTER
            ]
        ),
        Node(
            package='mavros',
            executable='mavros_node',
            prefix='xterm -hold -title "MAVROS2 Bridge" -e',
            output='screen',
            parameters=[
                {'fcu_url': 'udp://192.168.1.107:14555@'},
                {'system_id': 255},      # match whatever SYSID_MYGCS shows in QGC's parameter list
                {'component_id': 191},   # MAV_COMP_ID_ONBOARD_COMPUTER
            ]
        ),
    ])