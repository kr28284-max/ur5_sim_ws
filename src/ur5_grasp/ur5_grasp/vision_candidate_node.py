"""Bridge synchronized vision object/grasp poses directly to the UR5."""

from __future__ import annotations

import copy
import math
import time
from collections import deque

import rclpy
from geometry_msgs.msg import PoseStamped
from grasp_interfaces.msg import GraspCandidate
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from std_msgs.msg import Bool, String

from ur5_grasp.pose_transform import normalize_quaternion, quaternion_to_rpy


class VisionCandidateNode(Node):
    """Cache exact-time pose pairs and publish one on an explicit trigger."""

    def __init__(self):
        super().__init__('vision_candidate_node')
        self.declare_parameter('default_object_class', 'duplo')
        self.declare_parameter('candidate_max_age_sec', 2.0)
        self.object_class = str(
            self.get_parameter('default_object_class').value
        ).strip().lower()
        self.max_age = float(
            self.get_parameter('candidate_max_age_sec').value
        )
        self.object_history = deque(maxlen=30)
        self.latest_candidate = None
        self.latest_received_at = 0.0
        self.publisher = self.create_publisher(
            GraspCandidate, '/grasp/ur5/candidate', 10
        )
        self.create_subscription(
            PoseStamped, '/grasp/object_pose', self._object_cb, 10
        )
        self.create_subscription(
            PoseStamped,
            '/grasp/target_grasp_pose',
            self._grasp_cb,
            10,
        )
        self.create_subscription(
            String, '/grasp/target_class', self._class_cb, 10
        )
        self.create_subscription(
            Bool, '/grasp/ur5/vision_trigger', self._trigger_cb, 10
        )
        self.get_logger().info(
            'Vision bridge ready; waiting for synchronized object/grasp poses'
        )

    @staticmethod
    def _stamp(msg: PoseStamped):
        return msg.header.stamp.sec, msg.header.stamp.nanosec

    @staticmethod
    def _quaternion(msg: PoseStamped):
        orientation = msg.pose.orientation
        return normalize_quaternion((
            orientation.x,
            orientation.y,
            orientation.z,
            orientation.w,
        ))

    def _class_cb(self, msg: String):
        value = msg.data.strip().lower()
        if value in ('duplo', 'hammer'):
            self.object_class = value

    def _object_cb(self, msg: PoseStamped):
        if msg.header.frame_id:
            self.object_history.append(copy.deepcopy(msg))

    def _grasp_cb(self, grasp_pose: PoseStamped):
        if not grasp_pose.header.frame_id:
            return
        stamp = self._stamp(grasp_pose)
        object_pose = next((
            pose for pose in reversed(self.object_history)
            if self._stamp(pose) == stamp
        ), None)
        if object_pose is None:
            self.get_logger().warn(
                'Vision grasp pose has no exact-time object pose',
                throttle_duration_sec=2.0,
            )
            return
        try:
            object_q = self._quaternion(object_pose)
            grasp_q = self._quaternion(grasp_pose)
        except ValueError as exc:
            self.get_logger().warn(f'Vision quaternion rejected: {exc}')
            return
        candidate = GraspCandidate()
        candidate.header = copy.deepcopy(grasp_pose.header)
        candidate.object_class = self.object_class
        candidate.object_pose = copy.deepcopy(object_pose)
        candidate.grasp_pose = copy.deepcopy(grasp_pose)
        self.latest_candidate = candidate
        self.latest_received_at = time.monotonic()
        object_rpy = tuple(math.degrees(value) for value in quaternion_to_rpy(
            object_q
        ))
        grasp_rpy = tuple(math.degrees(value) for value in quaternion_to_rpy(
            grasp_q
        ))
        self.get_logger().info(
            'Fresh vision candidate cached: '
            f'frame={grasp_pose.header.frame_id}, '
            f'object_q={object_q}, object_rpy_deg={object_rpy}, '
            f'grasp_q={grasp_q}, grasp_rpy_deg={grasp_rpy}',
            throttle_duration_sec=1.0,
        )

    def _trigger_cb(self, msg: Bool):
        if not msg.data:
            return
        if self.latest_candidate is None:
            self.get_logger().error('No synchronized vision candidate available')
            return
        age = time.monotonic() - self.latest_received_at
        if age > self.max_age:
            self.get_logger().error(
                f'Latest vision candidate is stale: age={age:.2f}s'
            )
            return
        self.publisher.publish(copy.deepcopy(self.latest_candidate))
        self.get_logger().info(
            'Published fresh vision quaternion candidate to UR5'
        )


def main(args=None):
    rclpy.init(args=args)
    try:
        rclpy.spin(VisionCandidateNode())
    except (ExternalShutdownException, KeyboardInterrupt):
        pass
    finally:
        if rclpy.ok():
            rclpy.shutdown()
