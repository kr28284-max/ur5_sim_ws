import pytest

from ur5_grasp.snapshot import candidate_snapshot, pose_snapshot


def test_snapshot_copies_values_and_does_not_follow_new_frames():
    object_position = [1.0, 2.0, 3.0]
    object_pose = pose_snapshot('camera', object_position, [0.0, 0.0, 0.0, 2.0])
    grasp_pose = pose_snapshot('camera', [4.0, 5.0, 6.0], [0.0, 0.0, 0.0, 1.0])
    snapshot = candidate_snapshot('Duplo', object_pose, grasp_pose, 12, 34)

    object_position[0] = 99.0
    assert snapshot.object_pose.position == (1.0, 2.0, 3.0)
    assert snapshot.object_pose.orientation == (0.0, 0.0, 0.0, 1.0)
    assert snapshot.object_class == 'duplo'


def test_snapshot_rejects_unknown_class():
    pose = pose_snapshot('base_link', [0.0, 0.0, 0.0], [0.0, 0.0, 0.0, 1.0])
    with pytest.raises(ValueError):
        candidate_snapshot('unknown', pose, pose, 0, 0)
