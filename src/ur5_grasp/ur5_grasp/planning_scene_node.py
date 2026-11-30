"""Register table and snapshot objects in MoveIt's PlanningScene.

Gazebo does not synchronize entities to MoveIt. This node deliberately builds
the same primitive geometry and applies it through ``/apply_planning_scene``.
"""

from __future__ import annotations

import math
from collections import deque

import rclpy
import tf2_geometry_msgs
import tf2_ros
from geometry_msgs.msg import Pose, PoseStamped
from grasp_interfaces.msg import GraspCandidate
from moveit_msgs.msg import CollisionObject, PlanningScene
from moveit_msgs.srv import ApplyPlanningScene
from rclpy.duration import Duration
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.time import Time
from shape_msgs.msg import SolidPrimitive
from std_msgs.msg import String

from ur5_grasp.pose_transform import (
    BoxPrimitive,
    CylinderXPrimitive,
    contact_center_z,
    normalize_quaternion,
    quaternion_to_rpy,
)
from ur5_grasp.snapshot import candidate_snapshot, pose_snapshot


class PlanningSceneNode(Node):
    def __init__(self):
        super().__init__('planning_scene_node')
        self._declare_parameters()
        self.planning_frame = str(self.get_parameter('planning_frame').value)
        self.object_class = str(self.get_parameter('object_class').value).strip().lower()
        self.tf_buffer = tf2_ros.Buffer(cache_time=Duration(seconds=10.0))
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer, self)
        self.client = self.create_client(ApplyPlanningScene, '/apply_planning_scene')
        self.requests = deque()
        self.future = None
        self.current_label = ''
        self.create_subscription(String, '/grasp/target_class', self._class_cb, 10)
        self.create_subscription(
            GraspCandidate, '/grasp/ur5/candidate', self._candidate_cb, 10
        )
        self._queue_initial_scene()
        self.timer = self.create_timer(0.1, self._tick)

    def _declare_parameters(self):
        defaults = {
            'planning_frame': 'base_link',
            'tf_timeout_sec': 0.25,
            'object_class': 'duplo',
            'object_name': 'grasp_object',
            'object.x': 0.45,
            'object.y': 0.0,
            'object.orientation': [0.0, 0.0, 0.0, 1.0],
            'table.enabled': True,
            'table.name': 'ur5_grasp_table',
            'table.x': 0.65,
            'table.y': 0.0,
            # Keep this in the same base_link frame as Gazebo spawning.
            'table.surface_z': -0.045,
            'table.size': [1.0, 0.8, 0.06],
            'duplo.size': [0.0631, 0.0310, 0.0231],
            'hammer.length': 0.262,
            'hammer.handle_diameter': 0.026,
            'hammer.head_width': 0.081,
            'hammer.head_thickness': 0.030,
            'hammer.head_height': 0.040,
        }
        for name, value in defaults.items():
            self.declare_parameter(name, value)

    def _values(self, name):
        return tuple(float(value) for value in self.get_parameter(name).value)

    @staticmethod
    def _pose(position, quaternion=(0.0, 0.0, 0.0, 1.0)):
        pose = Pose()
        pose.position.x, pose.position.y, pose.position.z = position
        pose.orientation.x, pose.orientation.y, pose.orientation.z, pose.orientation.w = quaternion
        return pose

    @staticmethod
    def _box(size):
        primitive = SolidPrimitive()
        primitive.type = SolidPrimitive.BOX
        primitive.dimensions = list(size)
        return primitive

    @staticmethod
    def _cylinder(length, radius):
        primitive = SolidPrimitive()
        primitive.type = SolidPrimitive.CYLINDER
        primitive.dimensions = [float(length), float(radius)]
        return primitive

    def _class_cb(self, msg: String):
        value = msg.data.strip().lower()
        if value in ('duplo', 'hammer'):
            self.object_class = value

    def _queue_initial_scene(self):
        objects = []
        if bool(self.get_parameter('table.enabled').value):
            objects.append(self._table_object())
        quaternion = normalize_quaternion(self._values('object.orientation'))
        objects.append(self._collision_object(self.object_class, quaternion))
        self._queue_scene(objects, 'initial table and object')

    def _table_object(self):
        size = self._values('table.size')
        surface = float(self.get_parameter('table.surface_z').value)
        collision = CollisionObject()
        collision.header.frame_id = self.planning_frame
        collision.id = str(self.get_parameter('table.name').value)
        collision.pose = self._pose((
            float(self.get_parameter('table.x').value),
            float(self.get_parameter('table.y').value),
            surface - 0.5 * size[2],
        ))
        collision.primitives = [self._box(size)]
        collision.primitive_poses = [self._pose((0.0, 0.0, 0.0))]
        collision.operation = CollisionObject.ADD
        return collision

    def _collision_object(self, object_class, quaternion):
        collision = CollisionObject()
        collision.header.frame_id = self.planning_frame
        collision.id = str(self.get_parameter('object_name').value)
        collision.pose = self._pose((
            float(self.get_parameter('object.x').value),
            float(self.get_parameter('object.y').value),
            self._contact_z(object_class, quaternion),
        ), quaternion)
        if object_class == 'duplo':
            collision.primitives = [self._box(self._values('duplo.size'))]
            collision.primitive_poses = [self._pose((0.0, 0.0, 0.0))]
        elif object_class == 'hammer':
            length = float(self.get_parameter('hammer.length').value)
            diameter = float(self.get_parameter('hammer.handle_diameter').value)
            width = float(self.get_parameter('hammer.head_width').value)
            thickness = float(self.get_parameter('hammer.head_thickness').value)
            height = float(self.get_parameter('hammer.head_height').value)
            collision.primitives = [
                self._cylinder(length - thickness, 0.5 * diameter),
                self._box((thickness, width, height)),
            ]
            # MoveIt cylinders use local Z. Gazebo's handle is rotated to X.
            handle_q = (
                0.0,
                math.sin(math.pi / 4.0),
                0.0,
                math.cos(math.pi / 4.0),
            )
            collision.primitive_poses = [
                self._pose((-0.5 * thickness, 0.0, 0.0), handle_q),
                self._pose((0.5 * (length - thickness), 0.0, 0.0)),
            ]
        else:
            raise ValueError(f'unsupported object_class: {object_class!r}')
        collision.operation = CollisionObject.ADD
        return collision

    def _contact_z(self, object_class, quaternion):
        if object_class == 'duplo':
            boxes = [BoxPrimitive((0.0, 0.0, 0.0), self._values('duplo.size'))]
            cylinders = []
        else:
            length = float(self.get_parameter('hammer.length').value)
            diameter = float(self.get_parameter('hammer.handle_diameter').value)
            width = float(self.get_parameter('hammer.head_width').value)
            thickness = float(self.get_parameter('hammer.head_thickness').value)
            height = float(self.get_parameter('hammer.head_height').value)
            boxes = [BoxPrimitive(
                (0.5 * (length - thickness), 0.0, 0.0),
                (thickness, width, height),
            )]
            cylinders = [CylinderXPrimitive(
                (-0.5 * thickness, 0.0, 0.0),
                length - thickness,
                0.5 * diameter,
            )]
        return contact_center_z(
            float(self.get_parameter('table.surface_z').value),
            quaternion,
            boxes,
            cylinders,
        )

    def _candidate_cb(self, msg: GraspCandidate):
        try:
            object_class = msg.object_class.strip().lower()
            if object_class not in ('duplo', 'hammer'):
                object_class = self.object_class
            snapshot = candidate_snapshot(
                object_class,
                pose_snapshot(
                    msg.object_pose.header.frame_id,
                    (
                        msg.object_pose.pose.position.x,
                        msg.object_pose.pose.position.y,
                        msg.object_pose.pose.position.z,
                    ),
                    (
                        msg.object_pose.pose.orientation.x,
                        msg.object_pose.pose.orientation.y,
                        msg.object_pose.pose.orientation.z,
                        msg.object_pose.pose.orientation.w,
                    ),
                ),
                pose_snapshot(
                    msg.grasp_pose.header.frame_id,
                    (
                        msg.grasp_pose.pose.position.x,
                        msg.grasp_pose.pose.position.y,
                        msg.grasp_pose.pose.position.z,
                    ),
                    (
                        msg.grasp_pose.pose.orientation.x,
                        msg.grasp_pose.pose.orientation.y,
                        msg.grasp_pose.pose.orientation.z,
                        msg.grasp_pose.pose.orientation.w,
                    ),
                ),
                msg.header.stamp.sec,
                msg.header.stamp.nanosec,
            )
            object_q = self._transform_orientation(
                msg.object_pose, snapshot.object_pose.orientation
            )
            grasp_q = self._transform_orientation(
                msg.grasp_pose, snapshot.grasp_pose.orientation
            )
            self.get_logger().info(
                '[UR5 SIMULATION] immutable candidate snapshot\n'
                f'Object class: {snapshot.object_class}\n'
                f'Object q={object_q}, RPY={quaternion_to_rpy(object_q)}\n'
                f'Grasp q={grasp_q}, RPY={quaternion_to_rpy(grasp_q)}'
            )
            # The executor owns the target object's remove/attach/restore
            # lifecycle from this immutable snapshot. Queuing another world
            # update here would race with its collision-checked PICK plan.
        except (ValueError, tf2_ros.TransformException) as exc:
            self.get_logger().error(f'Rejected PlanningScene snapshot: {exc}')

    def _transform_orientation(self, source: PoseStamped, quaternion):
        if source.header.frame_id == self.planning_frame:
            return quaternion
        transform = self.tf_buffer.lookup_transform(
            self.planning_frame,
            source.header.frame_id,
            Time.from_msg(source.header.stamp),
            timeout=Duration(seconds=float(self.get_parameter('tf_timeout_sec').value)),
        )
        copied = PoseStamped()
        copied.header = source.header
        copied.pose.orientation.x, copied.pose.orientation.y = quaternion[0:2]
        copied.pose.orientation.z, copied.pose.orientation.w = quaternion[2:4]
        transformed = tf2_geometry_msgs.do_transform_pose_stamped(copied, transform)
        q = transformed.pose.orientation
        return normalize_quaternion((q.x, q.y, q.z, q.w))

    def _queue_scene(self, collision_objects, label):
        request = ApplyPlanningScene.Request()
        request.scene = PlanningScene()
        request.scene.is_diff = True
        request.scene.world.collision_objects = collision_objects
        self.requests.append((request, label))

    def _tick(self):
        if not self.client.service_is_ready():
            self.get_logger().info(
                'Waiting for /apply_planning_scene...',
                throttle_duration_sec=5.0,
            )
            return
        if self.future is not None and not self.future.done():
            return
        if self.future is not None:
            response = self.future.result()
            if response is not None and response.success:
                self.get_logger().info(
                    f'MoveIt PlanningScene registered: {self.current_label}'
                )
            else:
                self.get_logger().error(
                    f'MoveIt PlanningScene registration failed: {self.current_label}'
                )
            self.future = None
        if self.requests:
            request, self.current_label = self.requests.popleft()
            self.future = self.client.call_async(request)


def main(args=None):
    rclpy.init(args=args)
    try:
        rclpy.spin(PlanningSceneNode())
    except (ExternalShutdownException, KeyboardInterrupt):
        pass
    finally:
        if rclpy.ok():
            rclpy.shutdown()
