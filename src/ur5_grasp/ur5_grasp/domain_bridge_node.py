"""Bridge grasp requests/results between physical and simulation domains."""

from __future__ import annotations

import copy
import os
import threading

from grasp_interfaces.msg import GraspCandidate, GraspExecutionResult
from rclpy.context import Context
from rclpy.executors import SingleThreadedExecutor
from rclpy.node import Node
from std_msgs.msg import Bool


def _domain_from_environment(name: str, default: int) -> int:
    value = int(os.environ.get(name, str(default)))
    if value < 0 or value > 232:
        raise ValueError(f'{name} must be between 0 and 232')
    return value


class PhysicalDomainNode(Node):
    """Forward physical fallback candidates into the simulation domain."""

    def __init__(
        self,
        context,
        simulation_publisher,
        simulation_reset_publisher,
        domains,
    ):
        super().__init__('ur5_bridge_physical', context=context)
        self.simulation_publisher = simulation_publisher
        self.result_publisher = self.create_publisher(
            GraspExecutionResult, '/grasp/ur5/result', 10
        )
        self.create_subscription(
            GraspCandidate,
            '/grasp/ur5/candidate',
            self._candidate_cb,
            10,
        )
        self.simulation_reset_publisher = simulation_reset_publisher
        self.reset_done_publisher = self.create_publisher(
            Bool, '/grasp/ur5/reset_done', 10
        )
        self.create_subscription(
            Bool, '/grasp/ur5/reset', self._reset_cb, 10
        )
        self.get_logger().info(
            f'Physical bridge ready: domain {domains[0]} -> {domains[1]}'
        )

    def _candidate_cb(self, msg: GraspCandidate):
        self.simulation_publisher.publish(copy.deepcopy(msg))
        self.get_logger().info(
            'Forwarded physical object/grasp 6D candidate to UR5 simulation'
        )

    def _reset_cb(self, msg: Bool):
        self.simulation_reset_publisher.publish(copy.deepcopy(msg))
        self.get_logger().info('Forwarded UR5 reset request to simulation')


class SimulationDomainNode(Node):
    """Forward simulation execution results back to the physical router."""

    def __init__(self, context, domains):
        super().__init__('ur5_bridge_simulation', context=context)
        self.candidate_publisher = self.create_publisher(
            GraspCandidate, '/grasp/ur5/candidate', 10
        )
        self.reset_publisher = self.create_publisher(
            Bool, '/grasp/ur5/reset', 10
        )
        self.physical_publisher = None
        self.physical_reset_done_publisher = None
        self.create_subscription(
            GraspExecutionResult,
            '/grasp/ur5/result',
            self._result_cb,
            10,
        )
        self.create_subscription(
            Bool,
            '/grasp/ur5/reset_done',
            self._reset_done_cb,
            10,
        )
        self.get_logger().info(
            f'Simulation bridge ready: domain {domains[1]} -> {domains[0]}'
        )

    def _result_cb(self, msg: GraspExecutionResult):
        if self.physical_publisher is None:
            self.get_logger().error('Physical result publisher is unavailable')
            return
        self.physical_publisher.publish(copy.deepcopy(msg))
        self.get_logger().info('Forwarded UR5 result to physical router')

    def _reset_done_cb(self, msg: Bool):
        if self.physical_reset_done_publisher is None:
            self.get_logger().error(
                'Physical reset result publisher is unavailable'
            )
            return
        self.physical_reset_done_publisher.publish(copy.deepcopy(msg))
        self.get_logger().info('Forwarded UR5 reset result to physical router')


def main(args=None):
    physical_domain = _domain_from_environment(
        'GRASP_PHYSICAL_DOMAIN_ID', 4
    )
    simulation_domain = _domain_from_environment(
        'GRASP_SIMULATION_DOMAIN_ID', 44
    )
    if physical_domain == simulation_domain:
        raise ValueError('physical and simulation domains must be different')

    physical_context = Context()
    simulation_context = Context()
    physical_context.init(args=args, domain_id=physical_domain)
    simulation_context.init(args=args, domain_id=simulation_domain)
    domains = (physical_domain, simulation_domain)
    simulation_node = SimulationDomainNode(simulation_context, domains)
    physical_node = PhysicalDomainNode(
        physical_context,
        simulation_node.candidate_publisher,
        simulation_node.reset_publisher,
        domains,
    )
    simulation_node.physical_publisher = physical_node.result_publisher
    simulation_node.physical_reset_done_publisher = (
        physical_node.reset_done_publisher
    )
    physical_executor = SingleThreadedExecutor(context=physical_context)
    simulation_executor = SingleThreadedExecutor(context=simulation_context)
    physical_executor.add_node(physical_node)
    simulation_executor.add_node(simulation_node)
    physical_thread = threading.Thread(
        target=physical_executor.spin,
        daemon=True,
        name='physical-domain-executor',
    )
    simulation_thread = threading.Thread(
        target=simulation_executor.spin,
        daemon=True,
        name='simulation-domain-executor',
    )
    physical_thread.start()
    simulation_thread.start()
    try:
        physical_thread.join()
        simulation_thread.join()
    except KeyboardInterrupt:
        pass
    finally:
        physical_executor.shutdown()
        simulation_executor.shutdown()
        physical_node.destroy_node()
        simulation_node.destroy_node()
        physical_context.try_shutdown()
        simulation_context.try_shutdown()
