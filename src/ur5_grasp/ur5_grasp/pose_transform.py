"""ROS-independent pose helpers used by the UR5 simulation adapter."""

from __future__ import annotations

import math
from dataclasses import dataclass
from typing import Iterable, Sequence, Tuple


Vector3 = Tuple[float, float, float]
Quaternion = Tuple[float, float, float, float]


@dataclass(frozen=True)
class BoxPrimitive:
    """A box expressed in an object's local frame."""

    center: Vector3
    size: Vector3


@dataclass(frozen=True)
class CylinderXPrimitive:
    """A cylinder whose axis is the object's local X axis."""

    center: Vector3
    length: float
    radius: float


def normalize_quaternion(quaternion: Sequence[float]) -> Quaternion:
    if len(quaternion) != 4:
        raise ValueError('quaternion must contain x, y, z, w')
    values = tuple(float(value) for value in quaternion)
    if not all(math.isfinite(value) for value in values):
        raise ValueError('quaternion values must be finite')
    norm = math.sqrt(sum(value * value for value in values))
    if norm < 1.0e-12:
        raise ValueError('quaternion norm must be non-zero')
    return tuple(value / norm for value in values)  # type: ignore[return-value]


def multiply_quaternions(left: Sequence[float], right: Sequence[float]) -> Quaternion:
    """Compose x/y/z/w rotations, applying ``right`` and then ``left``."""
    lx, ly, lz, lw = normalize_quaternion(left)
    rx, ry, rz, rw = normalize_quaternion(right)
    return normalize_quaternion((
        lw * rx + lx * rw + ly * rz - lz * ry,
        lw * ry - lx * rz + ly * rw + lz * rx,
        lw * rz + lx * ry - ly * rx + lz * rw,
        lw * rw - lx * rx - ly * ry - lz * rz,
    ))


def rotate_vector(quaternion: Sequence[float], vector: Sequence[float]) -> Vector3:
    """Rotate a three-vector by an x/y/z/w quaternion."""
    if len(vector) != 3:
        raise ValueError('vector must contain x, y, z')
    rotation = quaternion_to_matrix(quaternion)
    values = tuple(float(value) for value in vector)
    return tuple(
        sum(rotation[row][column] * values[column] for column in range(3))
        for row in range(3)
    )  # type: ignore[return-value]


def compose_pose(
    position: Sequence[float],
    quaternion: Sequence[float],
    local_position: Sequence[float],
    local_quaternion: Sequence[float] = (0.0, 0.0, 0.0, 1.0),
) -> Tuple[Vector3, Quaternion]:
    """Compose a world pose with a pose expressed in its local frame."""
    if len(position) != 3:
        raise ValueError('position must contain x, y, z')
    offset = rotate_vector(quaternion, local_position)
    result_position = tuple(float(position[i]) + offset[i] for i in range(3))
    return (
        result_position,  # type: ignore[arg-type]
        multiply_quaternions(quaternion, local_quaternion),
    )


def relative_pose(
    parent_position: Sequence[float],
    parent_quaternion: Sequence[float],
    child_position: Sequence[float],
    child_quaternion: Sequence[float],
) -> Tuple[Vector3, Quaternion]:
    """Express a world-frame child pose in the parent pose's local frame."""
    if len(parent_position) != 3 or len(child_position) != 3:
        raise ValueError('positions must contain x, y, z')
    px, py, pz, pw = normalize_quaternion(parent_quaternion)
    inverse = (-px, -py, -pz, pw)
    displacement = tuple(
        float(child_position[index]) - float(parent_position[index])
        for index in range(3)
    )
    return (
        rotate_vector(inverse, displacement),
        multiply_quaternions(inverse, child_quaternion),
    )


def grasp_to_tcp_quaternion(grasp_quaternion: Sequence[float]) -> Quaternion:
    """Map the vision grasp frame to the Robotiq ``tool0`` frame.

    The rendered URDF mounts ``robotiq_85_base_link`` to ``tool0`` with an
    identity rotation.  Robotiq local +X spans the two fingers and local +Z
    points from the wrist toward the fingertips.  Those axes match the vision
    convention (+X closing direction, +Z approach direction), so no fixed
    correction is required.
    """
    return normalize_quaternion(grasp_quaternion)


def symmetric_tcp_quaternions(grasp_quaternion: Sequence[float]):
    """Return the two parallel-gripper candidates related by local Z pi."""
    first = grasp_to_tcp_quaternion(grasp_quaternion)
    half_turn_about_local_z = (0.0, 0.0, 1.0, 0.0)
    second = multiply_quaternions(first, half_turn_about_local_z)
    return first, second


def quaternion_to_matrix(quaternion: Sequence[float]):
    """Return a row-major 3x3 rotation matrix for an x/y/z/w quaternion."""
    x, y, z, w = normalize_quaternion(quaternion)
    return (
        (1.0 - 2.0 * (y * y + z * z), 2.0 * (x * y - z * w), 2.0 * (x * z + y * w)),
        (2.0 * (x * y + z * w), 1.0 - 2.0 * (x * x + z * z), 2.0 * (y * z - x * w)),
        (2.0 * (x * z - y * w), 2.0 * (y * z + x * w), 1.0 - 2.0 * (x * x + y * y)),
    )


def _rotated_center_z(center: Vector3, rotation) -> float:
    return sum(rotation[2][axis] * center[axis] for axis in range(3))


def lowest_local_z(
    quaternion: Sequence[float],
    boxes: Iterable[BoxPrimitive] = (),
    cylinders_x: Iterable[CylinderXPrimitive] = (),
) -> float:
    """Lowest world-Z coordinate relative to the rotated model origin."""
    rotation = quaternion_to_matrix(quaternion)
    bottoms = []
    for box in boxes:
        half = tuple(value * 0.5 for value in box.size)
        support = sum(abs(rotation[2][axis]) * half[axis] for axis in range(3))
        bottoms.append(_rotated_center_z(box.center, rotation) - support)
    for cylinder in cylinders_x:
        radial_support = cylinder.radius * math.hypot(rotation[2][1], rotation[2][2])
        axial_support = 0.5 * cylinder.length * abs(rotation[2][0])
        bottoms.append(
            _rotated_center_z(cylinder.center, rotation) - radial_support - axial_support
        )
    if not bottoms:
        raise ValueError('at least one primitive is required')
    return min(bottoms)


def contact_center_z(
    table_surface_z: float,
    quaternion: Sequence[float],
    boxes: Iterable[BoxPrimitive] = (),
    cylinders_x: Iterable[CylinderXPrimitive] = (),
) -> float:
    """Model-origin Z that puts the lowest rotated point on the table."""
    return float(table_surface_z) - lowest_local_z(quaternion, boxes, cylinders_x)


def quaternion_to_rpy(quaternion: Sequence[float]) -> Vector3:
    x, y, z, w = normalize_quaternion(quaternion)
    roll = math.atan2(2.0 * (w * x + y * z), 1.0 - 2.0 * (x * x + y * y))
    pitch_term = 2.0 * (w * y - z * x)
    pitch = (
        math.copysign(math.pi / 2.0, pitch_term)
        if abs(pitch_term) >= 1.0
        else math.asin(pitch_term)
    )
    yaw = math.atan2(2.0 * (w * z + x * y), 1.0 - 2.0 * (y * y + z * z))
    return roll, pitch, yaw
