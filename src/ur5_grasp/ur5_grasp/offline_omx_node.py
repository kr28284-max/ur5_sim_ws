"""Explicit NO-response fixture for testing the router without an OMX arm."""

import rclpy
from geometry_msgs.msg import PoseStamped
from grasp_interfaces.msg import GraspExecutionResult
from rclpy.node import Node
from std_msgs.msg import Bool


class OfflineOmxNode(Node):
    """Simulate readiness and infeasibility; never claim to evaluate IK."""

    def __init__(self):
        super().__init__('offline_omx_test_node')
        self.ready = self.create_publisher(
            Bool, '/grasp/openmanipulator/ready', 10
        )
        self.result = self.create_publisher(
            GraspExecutionResult, '/grasp/openmanipulator/result', 10
        )
        self.create_subscription(
            Bool, '/grasp/openmanipulator/prepare', self.prepare, 10
        )
        self.create_subscription(
            PoseStamped, '/grasp/openmanipulator/execute', self.reject, 10
        )
        self.get_logger().warn(
            'OFFLINE TEST: readiness and NO are simulated; no 4DOF IK check'
        )

    def prepare(self, msg):
        if msg.data:
            self.ready.publish(Bool(data=True))

    def reject(self, msg):
        result = GraspExecutionResult()
        result.header = msg.header
        result.robot_name = 'offline_omx_test'
        result.desired_pose = msg
        result.command_pose = msg
        result.feasible = False
        result.executed = False
        result.success = False
        result.message = 'OFFLINE TEST: forced NO to exercise UR5 fallback'
        self.result.publish(result)
        self.get_logger().warn(result.message)


def main(args=None):
    rclpy.init(args=args)
    node = OfflineOmxNode()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        rclpy.try_shutdown()
