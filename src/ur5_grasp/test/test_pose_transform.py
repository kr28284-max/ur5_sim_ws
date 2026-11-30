import math

import pytest

from ur5_grasp.planning_helpers import (
    remap_grasp_position,
    trajectory_path_cost,
)

from ur5_grasp.pose_transform import (
    BoxPrimitive,
    CylinderXPrimitive,
    contact_center_z,
    compose_pose,
    grasp_to_tcp_quaternion,
    lowest_local_z,
    multiply_quaternions,
    normalize_quaternion,
    relative_pose,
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


def test_relative_pose_inverts_compose_pose():
    parent_position = (0.4, -0.2, 0.7)
    parent_orientation = normalize_quaternion((0.1, 0.2, -0.3, 0.9))
    local_position = (0.02, -0.03, 0.16)
    local_orientation = normalize_quaternion((0.0, 0.4, 0.0, 0.9))
    child_position, child_orientation = compose_pose(
        parent_position,
        parent_orientation,
        local_position,
        local_orientation,
    )
    recovered_position, recovered_orientation = relative_pose(
        parent_position,
        parent_orientation,
        child_position,
        child_orientation,
    )
    assert recovered_position == pytest.approx(local_position)
    assert abs(sum(
        left * right
        for left, right in zip(recovered_orientation, local_orientation)
    )) == pytest.approx(1.0)


def test_remap_grasp_position_preserves_object_offset():
    assert remap_grasp_position(
        (0.30, -0.10, 0.20),
        (0.31, -0.12, 0.24),
        (0.45, 0.00, -0.03),
    ) == pytest.approx((0.46, -0.02, 0.01))


def test_trajectory_path_cost_sums_joint_motion():
    assert trajectory_path_cost([
        (0.0, 0.0),
        (0.5, -0.25),
        (0.75, -0.50),
    ]) == pytest.approx(1.25)


def test_duplo_center_grasp_stays_at_simulation_position_when_rotated():
    position = (0.45, 0.0, -0.03345)
    orientation = normalize_quaternion((0.3, 0.2, -0.4, 0.8))
    grasp_position, _ = compose_pose(
        position, orientation, (0.0, 0.0, 0.0)
    )
    assert grasp_position == pytest.approx(position)


def test_hammer_handle_grasp_offset_rotates_with_object():
    quarter_yaw = (0.0, 0.0, math.sin(math.pi / 4), math.cos(math.pi / 4))
    grasp_position, _ = compose_pose(
        (0.45, 0.0, -0.025), quarter_yaw, (-0.015, 0.0, 0.0)
    )
    assert grasp_position == pytest.approx((0.45, -0.015, -0.025))
