import os
import threading
import time

import pytest
import rclpy
from rclpy.executors import MultiThreadedExecutor
from rclpy.node import Node
from std_msgs.msg import Bool

from ur5_grasp.ur5_executor_node import Ur5ExecutorNode


def wait_for(predicate, timeout=2.0):
    """Wait until a ROS callback updates the expected test state."""
    deadline = time.monotonic() + timeout
    while time.monotonic() < deadline:
        if predicate():
            return True
        time.sleep(0.02)
    return False


@pytest.fixture
def graph(tmp_path):
    os.environ['ROS_LOG_DIR'] = str(tmp_path)
    rclpy.init()
    node = Ur5ExecutorNode()
    probe = Node('p1_reset_probe')
    executor = MultiThreadedExecutor(num_threads=2)
    executor.add_node(node)
    executor.add_node(probe)
    thread = threading.Thread(target=executor.spin, daemon=True)
    thread.start()
    yield node, probe
    executor.shutdown()
    thread.join(timeout=1.0)
    probe.destroy_node()
    node.destroy_node()
    rclpy.shutdown()


def install_fast_reset_stubs(node, calls):
    """Replace robot/Gazebo operations while preserving reset ordering."""
    node._command_gripper = lambda position, label: calls.append('open')
    node._plan_joint_target = lambda names, positions, label: (
        calls.append('plan_home') or object()
    )
    node._execute = lambda trajectory, label: calls.append('execute_home')
    node._wait_for_object_reset = lambda: calls.append('object_reset')
    node._remove_world_object = lambda: calls.append('remove_world')


def test_first_reset_skips_detach_and_completes(graph):
    node, probe = graph
    calls = []
    results = []
    install_fast_reset_stubs(node, calls)
    node.object_reset_pub.publish = (
        lambda msg: calls.append('request_delete')
    )
    probe.create_subscription(
        Bool, '/grasp/ur5/reset_done', results.append, 10
    )
    time.sleep(0.1)

    node._reset_cb(Bool(data=True))

    assert wait_for(lambda: results)
    assert results[-1].data
    assert calls == [
        'open',
        'plan_home',
        'execute_home',
        'request_delete',
        'object_reset',
        'remove_world',
    ]
    assert node.operation == node.IDLE


def test_held_object_is_detached_before_open(graph):
    node, probe = graph
    calls = []
    results = []
    install_fast_reset_stubs(node, calls)
    node.object_reset_pub.publish = (
        lambda msg: calls.append('request_delete')
    )
    node.gazebo_attached = True
    node.scene_attached_object = object()
    node._set_link_attachment = lambda attach: calls.append('detach')
    node._apply_detached_scene = lambda attached: calls.append('clear_scene')
    probe.create_subscription(
        Bool, '/grasp/ur5/reset_done', results.append, 10
    )
    time.sleep(0.1)

    node._reset_cb(Bool(data=True))

    assert wait_for(lambda: results)
    assert results[-1].data
    assert calls[:3] == ['detach', 'clear_scene', 'open']
    assert not node.gazebo_attached
    assert node.scene_attached_object is None
