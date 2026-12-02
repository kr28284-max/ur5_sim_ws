"""Keep Gazebo table/object geometry synchronized to accepted snapshots."""

from __future__ import annotations

from collections import deque
from dataclasses import dataclass
import time
from typing import Deque, Sequence

import rclpy
import tf2_geometry_msgs
import tf2_ros
from gazebo_msgs.srv import DeleteEntity, SpawnEntity
from geometry_msgs.msg import Pose, PoseStamped
from grasp_interfaces.msg import GraspCandidate
from rclpy.duration import Duration
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.time import Time
from std_msgs.msg import Bool, Header, String

from ur5_grasp.model_factory import duplo_sdf, hammer_sdf, table_sdf
from ur5_grasp.pose_transform import (
    BoxPrimitive,
    CylinderXPrimitive,
    contact_center_z,
    normalize_quaternion,
    quaternion_to_rpy,
)
from ur5_grasp.snapshot import candidate_snapshot, pose_snapshot


@dataclass(frozen=True)
class SpawnItem:
    name: str
    xml: str
    pose: Pose
    label: str
    ready_header: Header | None = None


class ObjectSpawnNode(Node):
    """Spawn defaults once, then replace only on an accepted UR5 candidate."""

    def __init__(self):
        super().__init__('object_spawn_node')
        self._declare_parameters()
        self.spawn_client = self.create_client(SpawnEntity, 'spawn_entity')
        self.delete_client = self.create_client(DeleteEntity, 'delete_entity')
        self.tf_buffer = tf2_ros.Buffer(cache_time=Duration(seconds=10.0))
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer, self)
        self.object_class = str(self.get_parameter('object_class').value).strip().lower()
        self.items: Deque[SpawnItem] = deque(self._build_initial_items())
        self.current_item = None
        self.phase = 'waiting'
        self.future = None
        self.spawn_not_before = 0.0
        self.reset_pending = False
        self.reset_settle_not_before = 0.0
        self.object_ready_pub = self.create_publisher(
            Header, '/grasp/ur5/object_ready', 10
        )
        self.object_reset_done_pub = self.create_publisher(
            Bool, '/grasp/ur5/object_reset_done', 10
        )
        self.create_subscription(String, '/grasp/target_class', self._class_cb, 10)
        self.create_subscription(
            GraspCandidate, '/grasp/ur5/candidate', self._candidate_cb, 10
        )
        self.create_subscription(
            Bool, '/grasp/ur5/object_reset', self._reset_cb, 10
        )
        self.timer = self.create_timer(0.1, self._tick)

    def _declare_parameters(self):
        parameters = {
            'replace_existing': True,
            'reference_frame': 'base_link',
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
            # The URDF mounts base_link at world Z=0.805 m; a -0.045 m
            # base-frame surface therefore remains at world Z=0.760 m.
            'table.surface_z': -0.045,
            'table.size': [1.0, 0.8, 0.06],
            'table.color': [0.32, 0.36, 0.42, 1.0],
            'duplo.size': [0.0631, 0.0310, 0.0231],
            'duplo.mass': 0.018,
            'duplo.color': [0.85, 0.08, 0.04, 1.0],
            'hammer.length': 0.262,
            'hammer.handle_diameter': 0.026,
            'hammer.head_width': 0.081,
            'hammer.head_thickness': 0.030,
            'hammer.head_height': 0.040,
            'hammer.mass': 0.45,
        }
        for name, value in parameters.items():
            self.declare_parameter(name, value)

    def _values(self, name: str) -> Sequence[float]:
        return tuple(float(value) for value in self.get_parameter(name).value)

    @staticmethod
    def _pose(x: float, y: float, z: float, quaternion: Sequence[float]) -> Pose:
        pose = Pose()
        pose.position.x, pose.position.y, pose.position.z = x, y, z
        pose.orientation.x, pose.orientation.y, pose.orientation.z, pose.orientation.w = quaternion
        return pose

    def _class_cb(self, msg: String):
        value = msg.data.strip().lower()
        if value in ('duplo', 'hammer'):
            self.object_class = value

    def _build_initial_items(self):
        items = []
        if bool(self.get_parameter('table.enabled').value):
            table_name = str(self.get_parameter('table.name').value)
            table_size = self._values('table.size')
            surface = float(self.get_parameter('table.surface_z').value)
            items.append(SpawnItem(
                table_name,
                table_sdf(table_name, table_size, self._values('table.color')),
                self._pose(
                    float(self.get_parameter('table.x').value),
                    float(self.get_parameter('table.y').value),
                    surface - 0.5 * table_size[2],
                    (0.0, 0.0, 0.0, 1.0),
                ),
                'table',
            ))
        items.append(self._object_item(
            self.object_class,
            normalize_quaternion(self._values('object.orientation')),
        ))
        return items

    def _object_item(self, object_class: str, quaternion: Sequence[float]):
        object_name = str(self.get_parameter('object_name').value)
        table_surface = float(self.get_parameter('table.surface_z').value)
        if object_class == 'duplo':
            size = self._values('duplo.size')
            boxes = [BoxPrimitive((0.0, 0.0, 0.0), tuple(size))]
            cylinders = []
            xml = duplo_sdf(
                object_name, size, float(self.get_parameter('duplo.mass').value),
                self._values('duplo.color'),
            )
        elif object_class == 'hammer':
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
                (-0.5 * thickness, 0.0, 0.0), length - thickness, 0.5 * diameter,
            )]
            xml = hammer_sdf(
                object_name, length, diameter, width, thickness, height,
                float(self.get_parameter('hammer.mass').value),
            )
        else:
            raise ValueError(f'unsupported object_class: {object_class!r}')
        quaternion = normalize_quaternion(quaternion)
        center_z = contact_center_z(table_surface, quaternion, boxes, cylinders)
        pose = self._pose(
            float(self.get_parameter('object.x').value),
            float(self.get_parameter('object.y').value),
            center_z,
            quaternion,
        )
        roll, pitch, yaw = quaternion_to_rpy(quaternion)
        self.get_logger().info(
            f'Prepared Gazebo {object_class}: xyz=({pose.position.x:.4f}, '
            f'{pose.position.y:.4f}, {pose.position.z:.4f}), '
            f'q={tuple(round(v, 6) for v in quaternion)}, '
            f'RPY=({roll:.4f}, {pitch:.4f}, {yaw:.4f}) rad'
        )
        return SpawnItem(object_name, xml, pose, 'object')

    def _candidate_cb(self, msg: GraspCandidate):
        """Take one immutable snapshot; later camera messages cannot alter it."""
        if self.reset_pending:
            self.get_logger().warn(
                'Ignored UR5 candidate while object reset is in progress'
            )
            return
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
            quaternion = self._orientation_in_planning_frame(
                msg.object_pose, snapshot.object_pose.orientation
            )
            item = self._object_item(snapshot.object_class, quaternion)
            self.items.append(SpawnItem(
                item.name,
                item.xml,
                item.pose,
                item.label,
                msg.header,
            ))
        except (ValueError, tf2_ros.TransformException) as exc:
            self.get_logger().error(f'Rejected UR5 object snapshot: {exc}')

    def _reset_cb(self, msg: Bool):
        if not msg.data:
            return
        if self.reset_pending:
            self.get_logger().warn('Object reset is already in progress')
            return
        self.reset_pending = True
        self.items = deque(
            item for item in self.items if item.label != 'object'
        )
        self.get_logger().info('Gazebo object reset requested')

    def _orientation_in_planning_frame(self, source: PoseStamped, quaternion):
        target = str(self.get_parameter('planning_frame').value)
        if source.header.frame_id == target:
            return quaternion
        transform = self.tf_buffer.lookup_transform(
            target,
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

    def _tick(self):
        if not self.spawn_client.service_is_ready() or not self.delete_client.service_is_ready():
            self.get_logger().info(
                'Waiting for Gazebo entity services...',
                throttle_duration_sec=5.0,
            )
            return
        if self.future is not None and not self.future.done():
            return
        if self.phase == 'reset_settling':
            if time.monotonic() < self.reset_settle_not_before:
                return
            self.reset_pending = False
            self.phase = 'waiting'
            self.current_item = None
            self.object_reset_done_pub.publish(Bool(data=True))
            self.get_logger().info('Gazebo object reset completed')
            return
        if (
            self.phase == 'settling_delete'
            and self.reset_pending
            and self.current_item.label == 'object'
        ):
            self.current_item = None
            self.phase = 'waiting'
        elif self.phase == 'settling_delete':
            if time.monotonic() < self.spawn_not_before:
                return
            self._send_spawn()
            return
        if self.future is not None:
            response = self.future.result()
            if self.phase == 'reset_deleting':
                success = self._delete_succeeded(response)
                if not success:
                    message = (
                        'no response'
                        if response is None
                        else response.status_message
                    )
                    self.get_logger().error(
                        f'Gazebo object reset failed: {message}'
                    )
                    self.reset_pending = False
                    self.phase = 'waiting'
                    self.future = None
                    self.current_item = None
                    self.object_reset_done_pub.publish(Bool(data=False))
                    return
                self.future = None
                self.phase = 'reset_settling'
                self.reset_settle_not_before = time.monotonic() + 0.5
                return
            if self.phase == 'deleting':
                # Gazebo acknowledges DeleteEntity before the world has always
                # removed the model. Re-spawning the same name immediately can
                # therefore create a model that the pending deletion removes
                # on a later simulation update. Wait briefly before spawning
                # the replacement so link-attacher can resolve it reliably.
                self.future = None
                self.phase = 'settling_delete'
                self.spawn_not_before = time.monotonic() + 0.5
                return
            if response is None or not response.success:
                message = 'no response' if response is None else response.status_message
                self.get_logger().error(
                    f'Gazebo {self.current_item.label} registration failed: {message}'
                )
            else:
                self.get_logger().info(
                    f'Gazebo {self.current_item.label} registered: {self.current_item.name}'
                )
                if (
                    self.current_item.ready_header is not None
                    and not self.reset_pending
                ):
                    self.object_ready_pub.publish(
                        self.current_item.ready_header
                    )
            self.future = None
            self.current_item = None
        if self.reset_pending:
            request = DeleteEntity.Request()
            request.name = str(self.get_parameter('object_name').value)
            self.phase = 'reset_deleting'
            self.future = self.delete_client.call_async(request)
            return
        if not self.items:
            return
        self.current_item = self.items.popleft()
        if bool(self.get_parameter('replace_existing').value):
            request = DeleteEntity.Request()
            request.name = self.current_item.name
            self.phase = 'deleting'
            self.future = self.delete_client.call_async(request)
        else:
            self._send_spawn()

    def _send_spawn(self):
        request = SpawnEntity.Request()
        request.name = self.current_item.name
        request.xml = self.current_item.xml
        request.initial_pose = self.current_item.pose
        request.reference_frame = str(self.get_parameter('reference_frame').value)
        self.phase = 'spawning'
        self.future = self.spawn_client.call_async(request)

    @staticmethod
    def _delete_succeeded(response) -> bool:
        if response is None:
            return False
        if response.success:
            return True
        message = response.status_message.lower()
        return 'not exist' in message or 'does not exist' in message


def main(args=None):
    rclpy.init(args=args)
    try:
        rclpy.spin(ObjectSpawnNode())
    except (ExternalShutdownException, KeyboardInterrupt):
        pass
    except (ValueError, TypeError) as exc:
        rclpy.logging.get_logger('object_spawn_node').fatal(str(exc))
    finally:
        if rclpy.ok():
            rclpy.shutdown()
