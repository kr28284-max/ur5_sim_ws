import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription, TimerAction
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    package_share = get_package_share_directory('ur5_grasp')
    upstream_share = get_package_share_directory('ur5e_golf_pick_place')
    config_file = os.path.join(package_share, 'config', 'ur5_grasp.yaml')
    robot_launch = os.path.join(upstream_share, 'launch', 'ur5e_robotiq_moveit.launch.py')

    gui_arg = DeclareLaunchArgument('gui', default_value='false')
    object_class_arg = DeclareLaunchArgument(
        'object_class', default_value='duplo', description='duplo or hammer'
    )
    start_robot_arg = DeclareLaunchArgument(
        'start_robot', default_value='true', description='Start Gazebo, UR5e, RViz and MoveIt'
    )
    execution_arg = DeclareLaunchArgument(
        'execution_enabled',
        default_value='false',
        description='Execute a fully planned pick/place sequence',
    )

    robot = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(robot_launch),
        launch_arguments={'gui': LaunchConfiguration('gui')}.items(),
        condition=IfCondition(LaunchConfiguration('start_robot')),
    )
    spawner = Node(
        package='ur5_grasp',
        executable='object_spawn_node',
        name='object_spawn_node',
        output='screen',
        parameters=[config_file, {
            'object_class': LaunchConfiguration('object_class'),
            'use_sim_time': True,
        }],
    )
    planning_scene = Node(
        package='ur5_grasp',
        executable='planning_scene_node',
        name='planning_scene_node',
        output='screen',
        parameters=[config_file, {
            'object_class': LaunchConfiguration('object_class'),
            'use_sim_time': True,
        }],
    )
    executor = Node(
        package='ur5_grasp',
        executable='ur5_executor_node',
        name='ur5_executor_node',
        output='screen',
        parameters=[config_file, {
            'object_class': LaunchConfiguration('object_class'),
            'execution_enabled': ParameterValue(
                LaunchConfiguration('execution_enabled'), value_type=bool
            ),
            'use_sim_time': True,
        }],
    )
    vision_bridge = Node(
        package='ur5_grasp',
        executable='vision_candidate_node',
        name='vision_candidate_node',
        output='screen',
        parameters=[config_file, {
            'default_object_class': LaunchConfiguration('object_class'),
            'use_sim_time': True,
        }],
    )

    # The node also waits for Gazebo services; the delay keeps startup logs clean.
    delayed_spawner = TimerAction(period=4.0, actions=[spawner])
    delayed_planning_scene = TimerAction(period=6.0, actions=[planning_scene])
    delayed_executor = TimerAction(period=8.0, actions=[executor])
    delayed_vision_bridge = TimerAction(period=8.0, actions=[vision_bridge])
    return LaunchDescription([
        gui_arg,
        object_class_arg,
        start_robot_arg,
        execution_arg,
        robot,
        delayed_spawner,
        delayed_planning_scene,
        delayed_executor,
        delayed_vision_bridge,
    ])
