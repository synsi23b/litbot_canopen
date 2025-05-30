#    Copyright 2022 Christoph Hellmann Santos
#
#    Licensed under the Apache License, Version 2.0 (the "License");
#    you may not use this file except in compliance with the License.
#    You may obtain a copy of the License at
#
#        http://www.apache.org/licenses/LICENSE-2.0
#
#    Unless required by applicable law or agreed to in writing, software
#    distributed under the License is distributed on an "AS IS" BASIS,
#    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
#    See the License for the specific language governing permissions and
#    limitations under the License.

from launch import LaunchDescription
#from launch.actions import DeclareLaunchArgument
from launch.substitutions import Command, FindExecutable, LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare
from ament_index_python.packages import get_package_share_directory
#from launch.actions import IncludeLaunchDescription
#from launch.launch_description_sources import PythonLaunchDescriptionSource


def generate_launch_description():

    robot_description_content = Command(
        [
            PathJoinSubstitution([FindExecutable(name="xacro")]),
            " ",
            PathJoinSubstitution(
                [
                    FindPackageShare("litbot_canopen_launch"),
                    "urdf/litbot_control",
                    "litbot_hardware.urdf.xacro",
                ]
            ),
        ]
    )
    robot_description = {"robot_description": robot_description_content}
    
    robot_control_config = PathJoinSubstitution(
        [FindPackageShare("litbot_canopen_launch"), "config/litbot_control", "ros2_controllers.yaml"]
    )

    slider_pub_config_file = PathJoinSubstitution(
        [FindPackageShare("litbot_canopen_launch"), "config/litbot_control", "slider_publisher_config.yaml"]
    )

    rviz_config_file = PathJoinSubstitution(
        [FindPackageShare("litbot_canopen_launch"), "rviz", "litbot.rviz"]
    )

    control_node = Node(
        package="controller_manager",
        executable="ros2_control_node",
        #parameters=[robot_description, robot_control_config],
        parameters=[robot_control_config],
        output="screen",
        remappings=[
            ("~/robot_description", "/robot_description")
        ]
    )

    joint_state_broadcaster_spawner = Node(
        package="controller_manager",
        executable="spawner",
        arguments=["joint_state_broadcaster", "--controller-manager", "/controller_manager"],
    )

    robot_joint_md80_larm_position_controller = Node(
		package="controller_manager",
		executable="spawner",
		arguments=["md80_larm_position_controller", "--controller-manager", "/controller_manager"],
	)

    robot_joint_md80_rarm_position_controller = Node(
		package="controller_manager",
		executable="spawner",
		arguments=["md80_rarm_position_controller", "--controller-manager", "/controller_manager"],
	)

    robot_joint_md80_body_position_controller = Node(
		package="controller_manager",
		executable="spawner",
		arguments=["md80_body_position_controller", "--controller-manager", "/controller_manager"],
	)

    robot_joint_lhand_pos_controller = Node(
		package="controller_manager",
		executable="spawner",
		arguments=["lhand_position_controller", "--controller-manager", "/controller_manager"],
	)

    robot_joint_left_forearm_position_controller = Node(
        package="controller_manager",
        executable="spawner",
        # arguments=["left_forearm_position_controller", "--controller-manager", "/conroller_manager"],
        arguments=["left_forearm_position_controller", "--controller-manager-timeout", "50"],
    )

    robot_joint_left_finger_position_controller = Node(
        package="controller_manager",
        executable="spawner",
        # arguments=["left_finger_position_controller", "--controller-manager", "/conroller_manager"],
        arguments=['left_finger_position_controller', '--controller-manager-timeout', '50'],
    )

    robot_state_publisher_node = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        output="both",
        parameters=[robot_description],
    )
    rviz_node = Node(
        package="rviz2",
        executable="rviz2",
        name="rviz2",
        output="both",
        arguments=["-d", rviz_config_file],
    )

    slider_publisher_node = Node(
        package="slider_publisher",
        executable="slider_publisher",
        name="position_slider",
        output="both",
        parameters=[{
            "config": slider_pub_config_file,
            "rate": 10.0
        }]
    )

    nodes_to_start = [
        robot_state_publisher_node,
        control_node,
        joint_state_broadcaster_spawner,
        rviz_node,
        robot_joint_md80_larm_position_controller,
        robot_joint_md80_rarm_position_controller,
        robot_joint_md80_body_position_controller,
        # robot_joint_lhand_pos_controller,
        robot_joint_left_forearm_position_controller,
        robot_joint_left_finger_position_controller,
        slider_publisher_node
    ]

    return LaunchDescription(nodes_to_start)
