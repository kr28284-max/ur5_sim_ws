"""Publish one known-position Duplo candidate without a camera or router."""

from __future__ import annotations

import copy
import time

import rclpy
from grasp_interfaces.msg import GraspCandidate
from rclpy.node import Node


class ManualPickNode(Node):
    """Send a fixed top-down grasp candidate to the UR5 executor."""

    def __init__(self):
        super().__init__('manual_pick_node')
        self.declare_parameter('frame_id', 'base_link')
        self.declare_parameter('object_class', 'duplo')
        self.declare_parameter('x', 0.45)
        self.declare_parameter('y', 0.0)
        self.declare_parameter('z', -0.03345)
        self.publisher = self.create_publisher(
            GraspCandidate, '/grasp/ur5/candidate', 10
        )

    def publish_candidate(self):
        frame_id = str(self.get_parameter('frame_id').value)
        position = (
            float(self.get_parameter('x').value),
            float(self.get_parameter('y').value),
            float(self.get_parameter('z').value),
        )
        message = GraspCandidate()
        message.header.stamp = self.get_clock().now().to_msg()
        message.header.frame_id = frame_id
        message.object_class = str(
            self.get_parameter('object_class').value
        )
        message.object_pose.header = copy.deepcopy(message.header)
        message.object_pose.pose.position.x = position[0]
        message.object_pose.pose.position.y = position[1]
        message.object_pose.pose.position.z = position[2]
        message.object_pose.pose.orientation.w = 1.0
        message.grasp_pose.header = copy.deepcopy(message.header)
        message.grasp_pose.pose.position.x = position[0]
        message.grasp_pose.pose.position.y = position[1]
        message.grasp_pose.pose.position.z = position[2]
        # Local +Z points from tool0 toward the fingers. A pi rotation about
        # X therefore makes the approach direction point vertically down.
        message.grasp_pose.pose.orientation.x = 1.0
        message.grasp_pose.pose.orientation.w = 0.0
        self.publisher.publish(message)
        self.get_logger().info(
            'Published manual top-down Duplo pick at '
            f'{frame_id} xyz={position}'
        )


def main(args=None):
    rclpy.init(args=args)
    node = ManualPickNode()
    try:
        deadline = time.monotonic() + 10.0
        while (
            rclpy.ok()
            and 'ur5_executor_node' not in node.get_node_names()
            and time.monotonic() < deadline
        ):
            rclpy.spin_once(node, timeout_sec=0.1)
        if 'ur5_executor_node' not in node.get_node_names():
            raise RuntimeError(
                'ur5_executor_node is unavailable; start ur5_grasp first'
            )
        node.publish_candidate()
        end = time.monotonic() + 0.5
        while rclpy.ok() and time.monotonic() < end:
            rclpy.spin_once(node, timeout_sec=0.05)
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()
