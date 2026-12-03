"""Collision-aware planner and guarded executor for UR5 grasp candidates."""

from __future__ import annotations

import copy
import math
import threading
import time
from typing import Sequence

import rclpy
import tf2_geometry_msgs
import tf2_ros
from action_msgs.msg import GoalStatus
from control_msgs.action import GripperCommand
from geometry_msgs.msg import Pose, PoseStamped
from grasp_interfaces.msg import GraspCandidate, GraspExecutionResult
from linkattacher_msgs.srv import AttachLink, DetachLink
from moveit_msgs.action import ExecuteTrajectory, MoveGroup
from moveit_msgs.msg import (
    AttachedCollisionObject,
    CollisionObject,
    Constraints,
    JointConstraint,
    MoveItErrorCodes,
    OrientationConstraint,
    PlanningScene,
    PositionConstraint,
    RobotState,
)
from moveit_msgs.srv import ApplyPlanningScene, GetCartesianPath
from rclpy.action import ActionClient
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.duration import Duration
from rclpy.executors import ExternalShutdownException
from rclpy.node import Node
from rclpy.time import Time
from shape_msgs.msg import SolidPrimitive
from std_msgs.msg import Bool, Header, String

from ur5_grasp.planning_helpers import (
    trajectory_path_cost,
)
from ur5_grasp.pose_transform import (
    BoxPrimitive,
    CylinderXPrimitive,
    compose_pose,
    contact_center_z,
    normalize_quaternion,
    relative_pose,
    symmetric_tcp_quaternions,
)
from ur5_grasp.snapshot import candidate_snapshot, pose_snapshot


class Ur5ExecutorNode(Node):
    """Plan symmetric TCP candidates and optionally execute through LIFT."""

    IDLE = 'IDLE'
    EXECUTING = 'EXECUTING'
    RESETTING = 'RESETTING'

    def __init__(self):
        super().__init__('ur5_executor_node')
        self._declare_parameters()
        self.callback_group = ReentrantCallbackGroup()
        self.planning_frame = str(self.get_parameter('planning_frame').value)
        self.group_name = str(self.get_parameter('move_group_name').value)
        self.ee_link = str(self.get_parameter('end_effector_link').value)
        self.object_class = str(
            self.get_parameter('object_class').value
        ).strip().lower()
        self.tf_buffer = tf2_ros.Buffer(cache_time=Duration(seconds=10.0))
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer, self)
        self.move_group = ActionClient(
            self,
            MoveGroup,
            str(self.get_parameter('move_group_action').value),
            callback_group=self.callback_group,
        )
        self.execute_trajectory = ActionClient(
            self,
            ExecuteTrajectory,
            '/execute_trajectory',
            callback_group=self.callback_group,
        )
        self.gripper = ActionClient(
            self,
            GripperCommand,
            '/robotiq_gripper_controller/gripper_cmd',
            callback_group=self.callback_group,
        )
        self.cartesian_path = self.create_client(
            GetCartesianPath,
            '/compute_cartesian_path',
            callback_group=self.callback_group,
        )
        self.attach_link = self.create_client(
            AttachLink, '/ATTACHLINK', callback_group=self.callback_group
        )
        self.detach_link = self.create_client(
            DetachLink, '/DETACHLINK', callback_group=self.callback_group
        )
        self.apply_planning_scene = self.create_client(
            ApplyPlanningScene,
            '/apply_planning_scene',
            callback_group=self.callback_group,
        )
        self.result_pub = self.create_publisher(
            GraspExecutionResult, '/grasp/ur5/result', 10
        )
        self.selected_pub = self.create_publisher(
            PoseStamped, '/grasp/ur5/selected_pregrasp_pose', 10
        )
        self.reset_done_pub = self.create_publisher(
            Bool, '/grasp/ur5/reset_done', 10
        )
        self.object_reset_pub = self.create_publisher(
            Bool, '/grasp/ur5/object_reset', 10
        )
        self.create_subscription(
            String, '/grasp/target_class', self._class_cb, 10
        )
        self.create_subscription(
            GraspCandidate,
            '/grasp/ur5/candidate',
            self._candidate_cb,
            10,
            callback_group=self.callback_group,
        )
        self.create_subscription(
            Bool,
            '/grasp/ur5/reset',
            self._reset_cb,
            10,
            callback_group=self.callback_group,
        )
        self.create_subscription(
            Bool,
            '/grasp/ur5/object_reset_done',
            self._object_reset_done_cb,
            10,
            callback_group=self.callback_group,
        )
        self.create_subscription(
            Header,
            '/grasp/ur5/object_ready',
            self._object_ready_cb,
            10,
            callback_group=self.callback_group,
        )
        self.state_lock = threading.Lock()
        self.state_changed = threading.Condition(self.state_lock)
        self.operation = self.IDLE
        self.object_reset_result = None
        self.ready_objects = set()
        self.gazebo_attached = False
        self.scene_attached_object = None
        mode = (
            'execution enabled'
            if bool(self.get_parameter('execution_enabled').value)
            else 'planning-only safety mode'
        )
        self.get_logger().info(
            f'UR5 executor ready on /grasp/ur5/candidate ({mode})'
        )

    def _declare_parameters(self):
        defaults = {
            'planning_frame': 'base_link',
            'move_group_name': 'arm_manipulator',
            'end_effector_link': 'tool0',
            'move_group_action': '/move_action',
            'object_class': 'duplo',
            'tf_timeout_sec': 0.5,
            'server_timeout_sec': 10.0,
            'result_timeout_sec': 20.0,
            'object_reset_timeout_sec': 15.0,
            'object_ready_timeout_sec': 10.0,
            'planning_time_sec': 3.0,
            'planning_attempts': 5,
            'position_tolerance_m': 0.005,
            'orientation_tolerance_rad': 0.05,
            'tcp_offset_z_m': 0.162,
            'pregrasp_distance_m': 0.10,
            'lift_distance_z_m': 0.12,
            'place.x': 0.75,
            'place.y': 0.20,
            'place.clearance_z_m': 0.005,
            'place.approach_height_m': 0.12,
            'place.retreat_height_m': 0.12,
            'cartesian_step_m': 0.005,
            'cartesian_jump_rad': 0.35,
            'min_cartesian_fraction': 0.999,
            'velocity_scale': 0.20,
            'acceleration_scale': 0.10,
            'execution_enabled': False,
            'task_mode': 'pick_only',
            'gripper.open_position': 0.0,
            'gripper.closed_position': 0.15,
            'gripper.max_effort': 20.0,
            'home.joint_names': [
                'shoulder_pan_joint',
                'shoulder_lift_joint',
                'elbow_joint',
                'wrist_1_joint',
                'wrist_2_joint',
                'wrist_3_joint',
            ],
            'home.joint_positions': [
                0.0, -1.57, 0.0, -1.57, 0.0, 0.0,
            ],
            'home.joint_tolerance_rad': 0.01,
            'gazebo.robot_model': 'cobot',
            # The fixed Robotiq base joint is collapsed by Gazebo. wrist_3 is
            # stable while the articulated fingers close around the object.
            'gazebo.robot_link': 'wrist_3_link',
            'gazebo.object_model': 'grasp_object',
            'gazebo.object_link': 'link',
            'touch_links': [
                'robotiq_85_base_link',
                'robotiq_85_left_knuckle_link',
                'robotiq_85_right_knuckle_link',
                'robotiq_85_left_finger_link',
                'robotiq_85_right_finger_link',
                'robotiq_85_left_inner_knuckle_link',
                'robotiq_85_right_inner_knuckle_link',
                'robotiq_85_left_finger_tip_link',
                'robotiq_85_right_finger_tip_link',
            ],
            'object.x': 0.45,
            'object.y': 0.0,
            'table.surface_z': -0.045,
            'duplo.size': [0.0631, 0.0310, 0.0231],
            'duplo.grasp_offset_xyz_m': [0.0, 0.0, 0.0],
            'hammer.grasp_offset_xyz_m': [-0.015, 0.0, 0.0],
            'hammer.length': 0.262,
            'hammer.handle_diameter': 0.026,
            'hammer.head_width': 0.081,
            'hammer.head_thickness': 0.030,
            'hammer.head_height': 0.040,
        }
        for name, value in defaults.items():
            self.declare_parameter(name, value)

    def _values(self, name: str):
        return tuple(float(value) for value in self.get_parameter(name).value)

    def _class_cb(self, msg: String):
        value = msg.data.strip().lower()
        if value in ('duplo', 'hammer'):
            self.object_class = value

    def _candidate_cb(self, msg: GraspCandidate):
        with self.state_lock:
            if self.operation != self.IDLE:
                self.get_logger().warn(
                    f'UR5 executor is {self.operation}; candidate ignored'
                )
                return
            self.operation = self.EXECUTING
            object_class = msg.object_class.strip().lower()
            if object_class not in ('duplo', 'hammer'):
                object_class = self.object_class
        thread = threading.Thread(
            target=self._plan_candidate,
            args=(copy.deepcopy(msg), object_class),
            daemon=True,
            name='ur5-grasp-planner',
        )
        thread.start()

    def _reset_cb(self, msg: Bool):
        if not msg.data:
            return
        with self.state_lock:
            if self.operation != self.IDLE:
                self.get_logger().error(
                    f'Cannot reset while executor is {self.operation}'
                )
                self.reset_done_pub.publish(Bool(data=False))
                return
            self.operation = self.RESETTING
            self.object_reset_result = None
            self.ready_objects.clear()
        threading.Thread(
            target=self._perform_reset,
            daemon=True,
            name='ur5-reset',
        ).start()

    def _object_reset_done_cb(self, msg: Bool):
        with self.state_changed:
            if self.operation != self.RESETTING:
                return
            self.object_reset_result = bool(msg.data)
            self.state_changed.notify_all()

    def _object_ready_cb(self, msg: Header):
        with self.state_changed:
            self.ready_objects.add((msg.stamp.sec, msg.stamp.nanosec))
            self.state_changed.notify_all()

    def _plan_candidate(self, msg: GraspCandidate, object_class: str):
        desired = PoseStamped()
        command = PoseStamped()
        attached = False
        scene_attached = False
        world_removed = False
        object_moved = False
        execution_started = False
        try:
            self._wait_for_object_ready(
                (msg.header.stamp.sec, msg.header.stamp.nanosec)
            )
            snapshot = candidate_snapshot(
                object_class,
                self._snapshot_pose(msg.object_pose),
                self._snapshot_pose(msg.grasp_pose),
                msg.header.stamp.sec,
                msg.header.stamp.nanosec,
            )
            # Physical poses must already be expressed in the physical base
            # convention. Transfer rotations numerically without importing
            # the physical camera/robot TF into the simulation graph.
            for pose in (msg.object_pose, msg.grasp_pose):
                if pose.header.frame_id != self.planning_frame:
                    raise ValueError(
                        'fallback poses must be expressed in base_link '
                        'on the physical side before crossing domains'
                    )
            object_q = self._quaternion(msg.object_pose)
            grasp_q = self._quaternion(msg.grasp_pose)
            simulated_object = (
                float(self.get_parameter('object.x').value),
                float(self.get_parameter('object.y').value),
                self._contact_z(snapshot.object_class, object_q),
            )
            pick_position, _ = compose_pose(
                simulated_object,
                object_q,
                self._values(
                    f'{snapshot.object_class}.grasp_offset_xyz_m'
                ),
            )
            desired = self._pose_stamped(pick_position, grasp_q, msg.header)
            pick_only = (
                str(self.get_parameter('task_mode').value) == 'pick_only'
            )
            placed_object = (
                float(self.get_parameter('place.x').value),
                float(self.get_parameter('place.y').value),
                simulated_object[2] + float(
                    self.get_parameter('place.clearance_z_m').value
                ),
            )
            place_delta = tuple(
                placed_object[axis] - simulated_object[axis]
                for axis in range(3)
            )
            self._remove_world_object()
            world_removed = True
            valid = []
            for index, orientation in enumerate(
                symmetric_tcp_quaternions(grasp_q), start=1
            ):
                tool_pick_position, _ = compose_pose(
                    pick_position,
                    orientation,
                    (0.0, 0.0, -float(
                        self.get_parameter('tcp_offset_z_m').value
                    )),
                )
                pregrasp_position, _ = compose_pose(
                    tool_pick_position,
                    orientation,
                    (0.0, 0.0, -float(
                        self.get_parameter('pregrasp_distance_m').value
                    )),
                )
                pregrasp = self._pose_stamped(
                    pregrasp_position, orientation, msg.header
                )
                tool_pick = self._pose_stamped(
                    tool_pick_position, orientation, msg.header
                )
                try:
                    response = self._plan_pose(pregrasp, index)
                    if response is None:
                        continue
                    approach = self._plan_cartesian(
                        self._planned_end_state(response),
                        tool_pick.pose,
                        f'candidate {index} PICK approach',
                    )
                    lift_pose = copy.deepcopy(tool_pick.pose)
                    lift_pose.position.z += float(
                        self.get_parameter('lift_distance_z_m').value
                    )
                    attached_object = self._attached_collision_object(
                        snapshot.object_class,
                        simulated_object,
                        object_q,
                        tool_pick,
                    )
                    lift_start = self._trajectory_end_state(approach)
                    lift_start.attached_collision_objects = [
                        copy.deepcopy(attached_object)
                    ]
                    lift = self._plan_cartesian(
                        lift_start,
                        lift_pose,
                        f'candidate {index} LIFT',
                    )
                    tool_place = PoseStamped()
                    trajectories = (
                        response.result.planned_trajectory,
                        approach,
                        lift,
                    )
                    if not pick_only:
                        tool_place_position = tuple(
                            tool_pick_position[axis] + place_delta[axis]
                            for axis in range(3)
                        )
                        tool_place = self._pose_stamped(
                            tool_place_position, orientation, msg.header
                        )
                        transfer_pose = copy.deepcopy(tool_place)
                        transfer_pose.pose.position.z += float(
                            self.get_parameter(
                                'place.approach_height_m'
                            ).value
                        )
                        transfer_start = self._trajectory_end_state(lift)
                        transfer_start.attached_collision_objects = [
                            copy.deepcopy(attached_object)
                        ]
                        transfer_response = self._plan_pose(
                            transfer_pose,
                            f'{index} TRANSFER',
                            start_state=transfer_start,
                        )
                        if transfer_response is None:
                            continue
                        place_start = self._planned_end_state(
                            transfer_response
                        )
                        place_start.attached_collision_objects = [
                            copy.deepcopy(attached_object)
                        ]
                        place = self._plan_cartesian(
                            place_start,
                            tool_place.pose,
                            f'candidate {index} PLACE descent',
                        )
                        trajectories += (
                            transfer_response.result.planned_trajectory,
                            place,
                        )
                except (RuntimeError, ValueError) as exc:
                    self.get_logger().warn(
                        f'UR5 candidate {index} rejected: {exc}'
                    )
                    continue
                cost = sum(
                    trajectory_path_cost(
                        point.positions
                        for point in trajectory.joint_trajectory.points
                    )
                    for trajectory in trajectories
                )
                valid.append((
                    cost,
                    index,
                    pregrasp,
                    tool_pick,
                    tool_place,
                    attached_object,
                    trajectories,
                ))

            if not valid:
                sequence = (
                    'PRE-GRASP, PICK and LIFT'
                    if pick_only
                    else 'PRE-GRASP, PICK, LIFT, TRANSFER and PLACE'
                )
                raise ValueError(
                    'neither symmetric UR5 candidate has complete '
                    f'collision-free {sequence} paths'
                )
            (
                cost,
                index,
                command,
                tool_pick,
                tool_place,
                attached_object,
                trajectories,
            ) = min(
                valid, key=lambda item: (item[0], item[1])
            )
            self.selected_pub.publish(command)
            if not bool(self.get_parameter('execution_enabled').value):
                self._apply_world_object(
                    snapshot.object_class,
                    simulated_object,
                    object_q,
                )
                world_removed = False
                self._publish_result(
                    msg,
                    desired,
                    command,
                    feasible=True,
                    message=(
                        f'planning-only candidate {index} selected; complete '
                        f'{"PICK/LIFT" if pick_only else "pick/place"} path '
                        f'cost={cost:.4f}'
                    ),
                )
                self.get_logger().info(
                    f'UR5 candidate {index}: complete '
                    f'{"PICK/LIFT" if pick_only else "pick/place"} path '
                    f'planned, cost {cost:.4f}; execution disabled'
                )
                return

            pregrasp_trajectory, pick_trajectory, lift_trajectory = (
                trajectories[:3]
            )
            execution_started = True
            self._command_gripper(
                float(self.get_parameter('gripper.open_position').value),
                'OPEN',
            )
            self._execute(pregrasp_trajectory, 'PRE-GRASP')
            self._execute(pick_trajectory, 'PICK')
            # Link Attacher is the simulated grasp constraint. Attach before
            # closing so the position controller cannot push the lightweight
            # block out of the jaws while chasing a fully closed setpoint.
            self._set_link_attachment(True)
            attached = True
            with self.state_lock:
                self.gazebo_attached = True
            object_moved = True
            self._apply_attached_scene(attached_object)
            scene_attached = True
            with self.state_lock:
                self.scene_attached_object = copy.deepcopy(attached_object)
            self._command_gripper(
                float(self.get_parameter('gripper.closed_position').value),
                'PARTIAL CLOSE',
            )
            self._execute(lift_trajectory, 'LIFT')
            if pick_only:
                self._publish_result(
                    msg,
                    desired,
                    tool_pick,
                    feasible=True,
                    executed=True,
                    success=True,
                    message=f'UR5 PICK/LIFT completed; cost={cost:.4f}',
                )
                self.get_logger().info(
                    f'UR5 candidate {index} PICK/LIFT execution completed; '
                    'object remains attached'
                )
                return
            transfer_trajectory, place_trajectory = trajectories[3:]
            self._execute(transfer_trajectory, 'TRANSFER')
            self._execute(place_trajectory, 'PLACE')
            self._command_gripper(
                float(self.get_parameter('gripper.open_position').value),
                'OPEN',
            )
            self._set_link_attachment(False)
            attached = False
            with self.state_lock:
                self.gazebo_attached = False
            self._apply_detached_scene(
                attached_object,
                snapshot.object_class,
                placed_object,
                object_q,
            )
            scene_attached = False
            with self.state_lock:
                self.scene_attached_object = None
            world_removed = False
            retreat_pose = copy.deepcopy(tool_place.pose)
            retreat_pose.position.z += float(
                self.get_parameter('place.retreat_height_m').value
            )
            retreat_start = RobotState()
            retreat_start.is_diff = True
            retreat = self._plan_cartesian(
                retreat_start,
                retreat_pose,
                'post-place RETREAT',
            )
            self._execute(retreat, 'RETREAT')
            self._publish_result(
                msg,
                desired,
                tool_place,
                feasible=True,
                executed=True,
                success=True,
                message=f'UR5 pick/place completed; cost={cost:.4f}',
            )
            self.get_logger().info(
                f'UR5 candidate {index} pick/place execution completed'
            )
        # Report a rejected request without terminating the callback thread.
        except Exception as exc:
            self.get_logger().error(f'UR5 candidate rejected: {exc}')
            if attached:
                try:
                    self._set_link_attachment(False)
                    with self.state_lock:
                        self.gazebo_attached = False
                except Exception as detach_exc:
                    self.get_logger().error(
                        f'failed to detach object during recovery: {detach_exc}'
                    )
            if scene_attached:
                try:
                    self._apply_detached_scene(attached_object)
                    with self.state_lock:
                        self.scene_attached_object = None
                except Exception as scene_exc:
                    self.get_logger().error(
                        'failed to clear MoveIt attached object during '
                        f'recovery: {scene_exc}'
                    )
            if world_removed and not object_moved:
                try:
                    self._apply_world_object(
                        snapshot.object_class,
                        simulated_object,
                        object_q,
                    )
                except Exception as world_exc:
                    self.get_logger().error(
                        'failed to restore MoveIt world object during '
                        f'recovery: {world_exc}'
                    )
            self._publish_result(
                msg,
                desired,
                command,
                feasible=False,
                executed=execution_started,
                message=str(exc),
            )
        finally:
            with self.state_changed:
                self.operation = self.IDLE
                self.state_changed.notify_all()

    def _wait_for_object_ready(self, key):
        timeout = float(
            self.get_parameter('object_ready_timeout_sec').value
        )
        deadline = time.monotonic() + timeout
        with self.state_changed:
            while rclpy.ok() and key not in self.ready_objects:
                remaining = deadline - time.monotonic()
                if remaining <= 0.0:
                    raise RuntimeError(
                        'Gazebo object creation timed out for candidate '
                        f'{key[0]}.{key[1]:09d}'
                    )
                self.state_changed.wait(timeout=min(remaining, 0.1))
            if key not in self.ready_objects:
                raise RuntimeError('Gazebo object creation was interrupted')
            self.ready_objects.remove(key)

    def _perform_reset(self):
        success = False
        try:
            with self.state_lock:
                gazebo_attached = self.gazebo_attached
                attached_object = copy.deepcopy(
                    self.scene_attached_object
                )
            if gazebo_attached:
                self._set_link_attachment(False)
                with self.state_lock:
                    self.gazebo_attached = False
            if attached_object is not None:
                self._apply_detached_scene(attached_object)
                with self.state_lock:
                    self.scene_attached_object = None
            self._command_gripper(
                float(self.get_parameter('gripper.open_position').value),
                'RESET OPEN',
            )
            # The detached object may remain in MoveIt's world scene at the
            # gripper. Clear both simulation and collision scene before HOME
            # planning, otherwise the HOME path can collide with it.
            self.object_reset_pub.publish(Bool(data=True))
            self._wait_for_object_reset()
            self._remove_world_object()
            home = self._plan_joint_target(
                self.get_parameter('home.joint_names').value,
                self.get_parameter('home.joint_positions').value,
                'HOME',
            )
            self._execute(home, 'HOME')
            success = True
            self.get_logger().info(
                'UR5 reset completed: detached, OPEN, object removed, HOME'
            )
        except Exception as exc:
            self.get_logger().error(f'UR5 reset failed: {exc}')
        finally:
            self.reset_done_pub.publish(Bool(data=success))
            with self.state_changed:
                self.operation = self.IDLE
                self.state_changed.notify_all()

    def _wait_for_object_reset(self):
        timeout = float(
            self.get_parameter('object_reset_timeout_sec').value
        )
        deadline = time.monotonic() + timeout
        with self.state_changed:
            while rclpy.ok() and self.object_reset_result is None:
                remaining = deadline - time.monotonic()
                if remaining <= 0.0:
                    raise RuntimeError('Gazebo object reset timed out')
                self.state_changed.wait(timeout=min(remaining, 0.1))
            if self.object_reset_result is not True:
                raise RuntimeError('Gazebo object reset was not successful')

    @staticmethod
    def _snapshot_pose(msg: PoseStamped):
        return pose_snapshot(
            msg.header.frame_id,
            (msg.pose.position.x, msg.pose.position.y, msg.pose.position.z),
            (
                msg.pose.orientation.x,
                msg.pose.orientation.y,
                msg.pose.orientation.z,
                msg.pose.orientation.w,
            ),
        )

    def _transform_pose(self, source: PoseStamped) -> PoseStamped:
        if not source.header.frame_id:
            raise ValueError('candidate pose has an empty frame_id')
        if source.header.frame_id == self.planning_frame:
            result = copy.deepcopy(source)
            quaternion = self._quaternion(result)
            result.pose.orientation.x = quaternion[0]
            result.pose.orientation.y = quaternion[1]
            result.pose.orientation.z = quaternion[2]
            result.pose.orientation.w = quaternion[3]
            return result
        transform = self.tf_buffer.lookup_transform(
            self.planning_frame,
            source.header.frame_id,
            Time.from_msg(source.header.stamp),
            timeout=Duration(
                seconds=float(self.get_parameter('tf_timeout_sec').value)
            ),
        )
        result = tf2_geometry_msgs.do_transform_pose_stamped(source, transform)
        result.header.frame_id = self.planning_frame
        quaternion = self._quaternion(result)
        result.pose.orientation.x = quaternion[0]
        result.pose.orientation.y = quaternion[1]
        result.pose.orientation.z = quaternion[2]
        result.pose.orientation.w = quaternion[3]
        return result

    @staticmethod
    def _position(msg: PoseStamped):
        return (msg.pose.position.x, msg.pose.position.y, msg.pose.position.z)

    @staticmethod
    def _quaternion(msg: PoseStamped):
        q = msg.pose.orientation
        return normalize_quaternion((q.x, q.y, q.z, q.w))

    def _contact_z(self, object_class: str, quaternion: Sequence[float]):
        if object_class == 'duplo':
            boxes = [BoxPrimitive(
                (0.0, 0.0, 0.0), self._values('duplo.size')
            )]
            cylinders = []
        elif object_class == 'hammer':
            length = float(self.get_parameter('hammer.length').value)
            diameter = float(
                self.get_parameter('hammer.handle_diameter').value
            )
            width = float(self.get_parameter('hammer.head_width').value)
            thickness = float(
                self.get_parameter('hammer.head_thickness').value
            )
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
        else:
            raise ValueError(f'unsupported object_class: {object_class!r}')
        return contact_center_z(
            float(self.get_parameter('table.surface_z').value),
            quaternion,
            boxes,
            cylinders,
        )

    @staticmethod
    def _pose(position, quaternion=(0.0, 0.0, 0.0, 1.0)):
        pose = Pose()
        pose.position.x, pose.position.y, pose.position.z = position
        (
            pose.orientation.x,
            pose.orientation.y,
            pose.orientation.z,
            pose.orientation.w,
        ) = quaternion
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

    def _object_collision(
        self,
        object_class: str,
        frame_id: str,
        position,
        quaternion,
    ) -> CollisionObject:
        collision = CollisionObject()
        collision.header.frame_id = frame_id
        collision.id = str(self.get_parameter('gazebo.object_model').value)
        collision.pose = self._pose(position, quaternion)
        if object_class == 'duplo':
            collision.primitives = [self._box(self._values('duplo.size'))]
            collision.primitive_poses = [self._pose((0.0, 0.0, 0.0))]
        elif object_class == 'hammer':
            length = float(self.get_parameter('hammer.length').value)
            diameter = float(
                self.get_parameter('hammer.handle_diameter').value
            )
            width = float(self.get_parameter('hammer.head_width').value)
            thickness = float(
                self.get_parameter('hammer.head_thickness').value
            )
            height = float(self.get_parameter('hammer.head_height').value)
            collision.primitives = [
                self._cylinder(length - thickness, 0.5 * diameter),
                self._box((thickness, width, height)),
            ]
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

    def _attached_collision_object(
        self,
        object_class: str,
        object_position,
        object_quaternion,
        tool_pose: PoseStamped,
    ) -> AttachedCollisionObject:
        relative_position, relative_quaternion = relative_pose(
            self._position(tool_pose),
            self._quaternion(tool_pose),
            object_position,
            object_quaternion,
        )
        attached = AttachedCollisionObject()
        attached.link_name = self.ee_link
        attached.object = self._object_collision(
            object_class,
            self.ee_link,
            relative_position,
            relative_quaternion,
        )
        attached.touch_links = [
            str(link) for link in self.get_parameter('touch_links').value
        ]
        return attached

    def _apply_scene(
        self,
        scene: PlanningScene,
        label: str,
        *,
        allow_noop: bool = False,
    ):
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.apply_planning_scene.wait_for_service(timeout_sec=timeout):
            raise RuntimeError('MoveIt planning scene service is unavailable')
        request = ApplyPlanningScene.Request()
        request.scene = scene
        response = self._wait_future(
            self.apply_planning_scene.call_async(request),
            f'{label} planning scene result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if not response.success and allow_noop:
            self.get_logger().info(
                f'{label}: target was already absent; continuing'
            )
            return
        if not response.success:
            raise RuntimeError(f'{label} planning scene update failed')

    def _apply_attached_scene(self, attached: AttachedCollisionObject):
        scene = PlanningScene()
        scene.is_diff = True
        scene.robot_state.is_diff = True
        scene.robot_state.attached_collision_objects = [
            copy.deepcopy(attached)
        ]
        self._apply_scene(scene, 'ATTACH object')

    def _remove_world_object(self):
        collision = CollisionObject()
        collision.header.frame_id = self.planning_frame
        collision.id = str(self.get_parameter('gazebo.object_model').value)
        collision.operation = CollisionObject.REMOVE
        scene = PlanningScene()
        scene.is_diff = True
        scene.world.collision_objects = [collision]
        # REMOVE is intentionally idempotent. A reset or prior recovery may
        # already have removed the world object from MoveIt while Gazebo has
        # just spawned the timestamp-matched replacement.
        self._apply_scene(
            scene,
            'remove grasp target for approach',
            allow_noop=True,
        )

    def _apply_world_object(
        self,
        object_class: str,
        object_position,
        object_quaternion,
    ):
        scene = PlanningScene()
        scene.is_diff = True
        scene.world.collision_objects = [self._object_collision(
            object_class,
            self.planning_frame,
            object_position,
            object_quaternion,
        )]
        self._apply_scene(scene, 'restore world object')

    def _apply_detached_scene(
        self,
        attached: AttachedCollisionObject,
        object_class: str | None = None,
        object_position=None,
        object_quaternion=None,
    ):
        removal = AttachedCollisionObject()
        removal.link_name = attached.link_name
        removal.object.id = attached.object.id
        removal.object.operation = CollisionObject.REMOVE
        scene = PlanningScene()
        scene.is_diff = True
        scene.robot_state.is_diff = True
        scene.robot_state.attached_collision_objects = [removal]
        if object_class is not None:
            scene.world.collision_objects = [self._object_collision(
                object_class,
                self.planning_frame,
                object_position,
                object_quaternion,
            )]
        self._apply_scene(scene, 'DETACH object')

    def _pose_stamped(self, position, quaternion, source_header):
        result = PoseStamped()
        result.header = copy.deepcopy(source_header)
        result.header.frame_id = self.planning_frame
        result.pose.position.x = position[0]
        result.pose.position.y = position[1]
        result.pose.position.z = position[2]
        result.pose.orientation.x = quaternion[0]
        result.pose.orientation.y = quaternion[1]
        result.pose.orientation.z = quaternion[2]
        result.pose.orientation.w = quaternion[3]
        return result

    def _plan_pose(
        self,
        target: PoseStamped,
        index,
        start_state: RobotState | None = None,
    ):
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.move_group.wait_for_server(timeout_sec=timeout):
            raise RuntimeError('MoveIt /move_action server is unavailable')
        goal = MoveGroup.Goal()
        goal.request.group_name = self.group_name
        goal.request.allowed_planning_time = float(
            self.get_parameter('planning_time_sec').value
        )
        goal.request.num_planning_attempts = int(
            self.get_parameter('planning_attempts').value
        )
        goal.request.max_velocity_scaling_factor = float(
            self.get_parameter('velocity_scale').value
        )
        goal.request.max_acceleration_scaling_factor = float(
            self.get_parameter('acceleration_scale').value
        )
        if start_state is not None:
            goal.request.start_state = start_state
        goal.request.goal_constraints.append(self._goal_constraints(target))
        goal.planning_options.plan_only = True
        goal.planning_options.replan = False
        goal_handle = self._wait_future(
            self.move_group.send_goal_async(goal),
            f'candidate {index} goal response',
            timeout,
        )
        if goal_handle is None or not goal_handle.accepted:
            return None
        response = self._wait_future(
            goal_handle.get_result_async(),
            f'candidate {index} planning result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if (
            response.status != GoalStatus.STATUS_SUCCEEDED
            or response.result.error_code.val != MoveItErrorCodes.SUCCESS
            or not response.result.planned_trajectory.joint_trajectory.points
        ):
            code = response.result.error_code.val
            self.get_logger().warn(
                f'UR5 candidate {index} planning failed: {code}'
            )
            return None
        return response

    def _plan_joint_target(self, names, positions, label: str):
        names = [str(name) for name in names]
        positions = [float(position) for position in positions]
        if not names or len(names) != len(positions):
            raise ValueError(
                'HOME joint names and positions must have equal length'
            )
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.move_group.wait_for_server(timeout_sec=timeout):
            raise RuntimeError('MoveIt /move_action server is unavailable')
        constraints = Constraints()
        tolerance = float(
            self.get_parameter('home.joint_tolerance_rad').value
        )
        for name, position in zip(names, positions):
            joint = JointConstraint()
            joint.joint_name = name
            joint.position = position
            joint.tolerance_above = tolerance
            joint.tolerance_below = tolerance
            joint.weight = 1.0
            constraints.joint_constraints.append(joint)
        goal = MoveGroup.Goal()
        goal.request.group_name = self.group_name
        goal.request.allowed_planning_time = float(
            self.get_parameter('planning_time_sec').value
        )
        goal.request.num_planning_attempts = int(
            self.get_parameter('planning_attempts').value
        )
        goal.request.max_velocity_scaling_factor = float(
            self.get_parameter('velocity_scale').value
        )
        goal.request.max_acceleration_scaling_factor = float(
            self.get_parameter('acceleration_scale').value
        )
        goal.request.goal_constraints.append(constraints)
        goal.planning_options.plan_only = True
        goal.planning_options.replan = False
        goal_handle = self._wait_future(
            self.move_group.send_goal_async(goal),
            f'{label} goal response',
            timeout,
        )
        if goal_handle is None or not goal_handle.accepted:
            raise RuntimeError(f'{label} planning goal was rejected')
        response = self._wait_future(
            goal_handle.get_result_async(),
            f'{label} planning result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if (
            response.status != GoalStatus.STATUS_SUCCEEDED
            or response.result.error_code.val != MoveItErrorCodes.SUCCESS
            or not response.result.planned_trajectory.joint_trajectory.points
        ):
            raise RuntimeError(
                f'{label} planning failed: '
                f'error={response.result.error_code.val}'
            )
        return response.result.planned_trajectory

    def _plan_cartesian(
        self,
        start_state: RobotState,
        waypoint: Pose,
        label: str,
    ):
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.cartesian_path.wait_for_service(timeout_sec=timeout):
            raise RuntimeError('MoveIt Cartesian path service is unavailable')
        request = GetCartesianPath.Request()
        request.header.frame_id = self.planning_frame
        request.start_state = start_state
        request.group_name = self.group_name
        request.link_name = self.ee_link
        request.waypoints = [copy.deepcopy(waypoint)]
        request.max_step = float(
            self.get_parameter('cartesian_step_m').value
        )
        request.revolute_jump_threshold = float(
            self.get_parameter('cartesian_jump_rad').value
        )
        request.avoid_collisions = True
        response = self._wait_future(
            self.cartesian_path.call_async(request),
            f'{label} planning result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        fraction = float(response.fraction)
        minimum = float(
            self.get_parameter('min_cartesian_fraction').value
        )
        if (
            response.error_code.val != MoveItErrorCodes.SUCCESS
            or not math.isfinite(fraction)
            or fraction < minimum
            or len(response.solution.joint_trajectory.points) < 2
        ):
            raise ValueError(
                f'{label} incomplete: fraction={fraction:.3f}, '
                f'error={response.error_code.val}'
            )
        return response.solution

    @staticmethod
    def _planned_end_state(move_group_response) -> RobotState:
        trajectory = (
            move_group_response.result.planned_trajectory.joint_trajectory
        )
        if not trajectory.joint_names or not trajectory.points:
            raise ValueError('MoveIt plan has no final joint state')
        final_positions = trajectory.points[-1].positions
        if len(final_positions) != len(trajectory.joint_names):
            raise ValueError('MoveIt final joint state is incomplete')
        state = copy.deepcopy(move_group_response.result.trajectory_start)
        state.is_diff = True
        positions = dict(zip(
            state.joint_state.name,
            state.joint_state.position,
        ))
        positions.update(zip(trajectory.joint_names, final_positions))
        state.joint_state.name = list(positions)
        state.joint_state.position = list(positions.values())
        state.joint_state.velocity = []
        state.joint_state.effort = []
        return state

    @staticmethod
    def _trajectory_end_state(robot_trajectory) -> RobotState:
        trajectory = robot_trajectory.joint_trajectory
        if not trajectory.joint_names or not trajectory.points:
            raise ValueError('Cartesian plan has no final joint state')
        final_positions = trajectory.points[-1].positions
        if len(final_positions) != len(trajectory.joint_names):
            raise ValueError('Cartesian final joint state is incomplete')
        state = RobotState()
        state.is_diff = True
        state.joint_state.name = list(trajectory.joint_names)
        state.joint_state.position = list(final_positions)
        return state

    def _execute(self, trajectory, label: str):
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.execute_trajectory.wait_for_server(timeout_sec=timeout):
            raise RuntimeError('MoveIt trajectory execution is unavailable')
        goal = ExecuteTrajectory.Goal()
        goal.trajectory = trajectory
        goal_handle = self._wait_future(
            self.execute_trajectory.send_goal_async(goal),
            f'{label} execution goal response',
            timeout,
        )
        if goal_handle is None or not goal_handle.accepted:
            raise RuntimeError(f'{label} execution goal was rejected')
        response = self._wait_future(
            goal_handle.get_result_async(),
            f'{label} execution result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if (
            response.status != GoalStatus.STATUS_SUCCEEDED
            or response.result.error_code.val != MoveItErrorCodes.SUCCESS
        ):
            raise RuntimeError(
                f'{label} execution failed: '
                f'error={response.result.error_code.val}'
            )

    def _command_gripper(self, position: float, label: str):
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not self.gripper.wait_for_server(timeout_sec=timeout):
            raise RuntimeError('gripper action server is unavailable')
        goal = GripperCommand.Goal()
        goal.command.position = position
        goal.command.max_effort = float(
            self.get_parameter('gripper.max_effort').value
        )
        goal_handle = self._wait_future(
            self.gripper.send_goal_async(goal),
            f'gripper {label} goal response',
            timeout,
        )
        if goal_handle is None or not goal_handle.accepted:
            raise RuntimeError(f'gripper {label} goal was rejected')
        response = self._wait_future(
            goal_handle.get_result_async(),
            f'gripper {label} result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if response.status != GoalStatus.STATUS_SUCCEEDED:
            raise RuntimeError(
                f'gripper {label} failed with status {response.status}'
            )

    def _set_link_attachment(self, attach: bool):
        client = self.attach_link if attach else self.detach_link
        service_type = AttachLink if attach else DetachLink
        label = 'ATTACH' if attach else 'DETACH'
        timeout = float(self.get_parameter('server_timeout_sec').value)
        if not client.wait_for_service(timeout_sec=timeout):
            raise RuntimeError(f'Gazebo {label} service is unavailable')
        request = service_type.Request()
        request.model1_name = str(
            self.get_parameter('gazebo.robot_model').value
        )
        request.link1_name = str(
            self.get_parameter('gazebo.robot_link').value
        )
        request.model2_name = str(
            self.get_parameter('gazebo.object_model').value
        )
        request.link2_name = str(
            self.get_parameter('gazebo.object_link').value
        )
        response = self._wait_future(
            client.call_async(request),
            f'Gazebo {label} result',
            float(self.get_parameter('result_timeout_sec').value),
        )
        if not response.success:
            raise RuntimeError(f'Gazebo {label} failed: {response.message}')
        self.get_logger().info(f'Gazebo {label}: {response.message}')

    def _goal_constraints(self, target: PoseStamped) -> Constraints:
        constraints = Constraints()
        position = PositionConstraint()
        position.header.frame_id = self.planning_frame
        position.link_name = self.ee_link
        box = SolidPrimitive()
        box.type = SolidPrimitive.BOX
        tolerance = float(self.get_parameter('position_tolerance_m').value)
        box.dimensions = [2.0 * tolerance] * 3
        position.constraint_region.primitives.append(box)
        position.constraint_region.primitive_poses.append(
            copy.deepcopy(target.pose)
        )
        position.weight = 1.0
        constraints.position_constraints.append(position)
        orientation = OrientationConstraint()
        orientation.header.frame_id = self.planning_frame
        orientation.link_name = self.ee_link
        orientation.orientation = copy.deepcopy(target.pose.orientation)
        angular = float(self.get_parameter('orientation_tolerance_rad').value)
        orientation.absolute_x_axis_tolerance = angular
        orientation.absolute_y_axis_tolerance = angular
        orientation.absolute_z_axis_tolerance = angular
        orientation.weight = 1.0
        constraints.orientation_constraints.append(orientation)
        return constraints

    @staticmethod
    def _wait_future(future, label: str, timeout: float):
        deadline = time.monotonic() + timeout
        while rclpy.ok() and not future.done():
            if time.monotonic() >= deadline:
                raise RuntimeError(f'{label} timed out')
            time.sleep(0.02)
        if not future.done():
            raise RuntimeError(f'{label} interrupted by shutdown')
        exception = future.exception()
        if exception is not None:
            raise RuntimeError(f'{label} failed: {exception}') from exception
        return future.result()

    def _publish_result(
        self,
        source: GraspCandidate,
        desired: PoseStamped,
        command: PoseStamped,
        *,
        feasible: bool,
        executed: bool = False,
        success: bool = False,
        message: str,
    ):
        result = GraspExecutionResult()
        result.header = source.header
        result.robot_name = 'ur5e_sim'
        result.feasible = feasible
        result.executed = executed
        result.success = success
        result.desired_pose = desired
        result.command_pose = command
        result.position_residual_m = 0.0 if feasible else math.inf
        result.orientation_residual_rad = 0.0 if feasible else math.inf
        result.message = message
        self.result_pub.publish(result)


def main(args=None):
    rclpy.init(args=args)
    try:
        rclpy.spin(Ur5ExecutorNode())
    except (ExternalShutdownException, KeyboardInterrupt):
        pass
    finally:
        if rclpy.ok():
            rclpy.shutdown()
