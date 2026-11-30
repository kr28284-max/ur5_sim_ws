"""Exercise the original NO fallback path using live vision and no arm."""

from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(
            package='grasp_control',
            executable='grasp_router_node',
            name='grasp_router_node',
            output='screen',
            parameters=[{
                'fallback_backend': 'ur5',
                'enable_keyboard_menu': False,
            }],
            remappings=[
                ('/grasp/base/object_pose', '/grasp/object_pose'),
                ('/grasp/base/desired_grasp_pose', '/grasp/target_grasp_pose'),
            ],
        ),
        Node(
            package='ur5_grasp',
            executable='offline_omx_node',
            output='screen',
        ),
    ])
