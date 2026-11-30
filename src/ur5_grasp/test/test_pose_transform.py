import math

import pytest

from ur5_grasp.pose_transform import (
    BoxPrimitive,
    CylinderXPrimitive,
    contact_center_z,
    compose_pose,
    grasp_to_tcp_quaternion,
    lowest_local_z,
    multiply_quaternions,
    normalize_quaternion,
    symmetric_tcp_quaternions,
)


def test_normalize_rejects_zero_quaternion():
    with pytest.raises(ValueError):
        normalize_quaternion((0.0, 0.0, 0.0, 0.0))


def test_normalize_rejects_non_finite_quaternion():
    with pytest.raises(ValueError):
        normalize_quaternion((0.0, 0.0, math.nan, 1.0))


def test_duplo_identity_contacts_with_half_height():
    box = BoxPrimitive((0.0, 0.0, 0.0), (0.0631, 0.0310, 0.0231))
    assert contact_center_z(0.76, (0.0, 0.0, 0.0, 1.0), [box]) == pytest.approx(
        0.76 + 0.0231 / 2.0
    )


def test_duplo_quarter_pitch_uses_half_length():
    angle = math.pi / 2.0
    quaternion = (0.0, math.sin(angle / 2.0), 0.0, math.cos(angle / 2.0))
    box = BoxPrimitive((0.0, 0.0, 0.0), (0.0631, 0.0310, 0.0231))
    assert lowest_local_z(quaternion, [box]) == pytest.approx(-0.0631 / 2.0)


def test_hammer_identity_bottom_is_head_height():
    head = BoxPrimitive((0.116, 0.0, 0.0), (0.030, 0.081, 0.040))
    handle = CylinderXPrimitive((-0.015, 0.0, 0.0), 0.232, 0.013)
    assert lowest_local_z((0.0, 0.0, 0.0, 1.0), [head], [handle]) == pytest.approx(-0.020)


def test_vision_grasp_axes_map_directly_to_ur5_tool0():
    grasp = normalize_quaternion((0.1, -0.2, 0.3, 0.9))
    assert grasp_to_tcp_quaternion(grasp) == pytest.approx(grasp)


def test_parallel_gripper_candidates_differ_by_local_z_half_turn():
    grasp = normalize_quaternion((0.2, 0.1, -0.3, 0.8))
    first, second = symmetric_tcp_quaternions(grasp)
    expected = multiply_quaternions(first, (0.0, 0.0, 1.0, 0.0))
    assert second == pytest.approx(expected)
    assert abs(sum(a * b for a, b in zip(first, second))) == pytest.approx(0.0)


def test_object_and_grasp_rotations_remain_independent():
    object_q = normalize_quaternion((0.0, 0.0, 0.0, 1.0))
    grasp_q = normalize_quaternion((0.0, math.sin(math.pi / 4.0), 0.0, math.cos(math.pi / 4.0)))
    assert grasp_to_tcp_quaternion(grasp_q) != pytest.approx(object_q)


def test_compose_pose_rotates_local_primitive_center():
    quarter_yaw = (0.0, 0.0, math.sin(math.pi / 4.0), math.cos(math.pi / 4.0))
    position, orientation = compose_pose(
        (1.0, 2.0, 3.0), quarter_yaw, (0.1, 0.0, 0.0)
    )
    assert position == pytest.approx((1.0, 2.1, 3.0))
    assert orientation == pytest.approx(quarter_yaw)
