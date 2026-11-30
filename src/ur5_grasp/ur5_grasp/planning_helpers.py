"""ROS-independent helpers for selecting a UR5 grasp plan."""

from __future__ import annotations

import math
from typing import Iterable, Sequence, Tuple


Vector3 = Tuple[float, float, float]


def remap_grasp_position(
    source_object_position: Sequence[float],
    source_grasp_position: Sequence[float],
    simulated_object_position: Sequence[float],
) -> Vector3:
    """Preserve the measured object-to-grasp offset at a fixed sim position."""
    if not all(len(values) == 3 for values in (
        source_object_position,
        source_grasp_position,
        simulated_object_position,
    )):
        raise ValueError('all positions must contain x, y, z')
    values = tuple(
        float(simulated_object_position[index])
        + float(source_grasp_position[index])
        - float(source_object_position[index])
        for index in range(3)
    )
    if not all(math.isfinite(value) for value in values):
        raise ValueError('remapped grasp position must be finite')
    return values  # type: ignore[return-value]


def trajectory_path_cost(points: Iterable[Sequence[float]]) -> float:
    """Return joint-space L1 path length for deterministic plan comparison."""
    samples = [tuple(float(value) for value in point) for point in points]
    if not samples:
        raise ValueError('trajectory must contain at least one point')
    if any(
        not all(math.isfinite(value) for value in point)
        for point in samples
    ):
        raise ValueError('trajectory contains a non-finite joint value')
    width = len(samples[0])
    if width == 0 or any(len(point) != width for point in samples):
        raise ValueError('trajectory points must have equal non-zero width')
    return sum(
        sum(abs(current - previous) for current, previous in zip(right, left))
        for left, right in zip(samples, samples[1:])
    )
