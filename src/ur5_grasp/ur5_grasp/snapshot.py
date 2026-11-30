"""Immutable, ROS-independent candidate snapshots."""

from __future__ import annotations

from dataclasses import dataclass
from typing import Sequence, Tuple

from ur5_grasp.pose_transform import normalize_quaternion


Vector3 = Tuple[float, float, float]
Quaternion = Tuple[float, float, float, float]


@dataclass(frozen=True)
class PoseSnapshot:
    frame_id: str
    position: Vector3
    orientation: Quaternion


@dataclass(frozen=True)
class CandidateSnapshot:
    object_class: str
    object_pose: PoseSnapshot
    grasp_pose: PoseSnapshot
    stamp_sec: int
    stamp_nanosec: int


def pose_snapshot(
    frame_id: str,
    position: Sequence[float],
    orientation: Sequence[float],
) -> PoseSnapshot:
    """Copy mutable message values into an immutable validated pose."""
    if len(position) != 3:
        raise ValueError('position must contain x, y, z')
    values = tuple(float(value) for value in position)
    return PoseSnapshot(str(frame_id), values, normalize_quaternion(orientation))


def candidate_snapshot(
    object_class: str,
    object_pose: PoseSnapshot,
    grasp_pose: PoseSnapshot,
    stamp_sec: int,
    stamp_nanosec: int,
) -> CandidateSnapshot:
    normalized_class = str(object_class).strip().lower()
    if normalized_class not in ('duplo', 'hammer'):
        raise ValueError(f'unsupported object_class: {normalized_class!r}')
    return CandidateSnapshot(
        normalized_class,
        object_pose,
        grasp_pose,
        int(stamp_sec),
        int(stamp_nanosec),
    )
