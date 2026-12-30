#!/usr/bin/env python3
"""
Pretend robot skills, for testing the mission without a robot.

Each skill has two parameters:
  <skill>.behavior    succeed, fail or hang (runs until it is canceled)
  <skill>.duration_s  time until it succeeds or fails
"""

import time

from nav2_msgs.action import NavigateToPose
import rclpy
from rclpy.action import ActionServer, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import ExternalShutdownException, MultiThreadedExecutor
from rclpy.node import Node
from serving_interfaces.action import AlignToTarget, DetectObject, HandOver, PickObject
from serving_interfaces.msg import Outcome

# Skill name: action type, code reported on failure
SKILLS = {
    'navigate_to_pose': (NavigateToPose, None),
    'align_to_target': (AlignToTarget, Outcome.UNREACHABLE),
    'detect_object': (DetectObject, Outcome.NOT_FOUND),
    'pick_object': (PickObject, Outcome.GRASP_FAILED),
    'hand_over': (HandOver, Outcome.INTERNAL_ERROR),
}
BEHAVIORS = ('succeed', 'fail', 'hang')


class MockSkills(Node):

    def __init__(self):
        super().__init__('mock_skills')
        # Lets a cancel be handled while a skill is running.
        group = ReentrantCallbackGroup()
        self._servers = []
        for name, (action_type, _) in SKILLS.items():
            self.declare_parameter(f'{name}.behavior', 'succeed')
            self.declare_parameter(f'{name}.duration_s', 1.0)
            self._servers.append(
                ActionServer(
                    self,
                    action_type,
                    name,
                    execute_callback=lambda goal, name=name: self._execute(name, goal),
                    cancel_callback=lambda _: CancelResponse.ACCEPT,
                    callback_group=group,
                )
            )

    def _execute(self, name, goal_handle):
        behavior = self.get_parameter(f'{name}.behavior').value
        duration = self.get_parameter(f'{name}.duration_s').value
        if behavior not in BEHAVIORS:
            self.get_logger().error(f'{name}: unknown behavior "{behavior}", failing instead')
            behavior = 'fail'
        self.get_logger().info(f'{name}: started, will {behavior}')

        end = time.monotonic() + duration
        while behavior == 'hang' or time.monotonic() < end:
            if goal_handle.is_cancel_requested:
                goal_handle.canceled()
                self.get_logger().info(f'{name}: canceled')
                return self._result(name, Outcome.CANCELED)
            if not rclpy.ok():
                break
            time.sleep(0.02)

        if behavior == 'succeed':
            goal_handle.succeed()
            return self._result(name, Outcome.SUCCESS)
        goal_handle.abort()
        return self._result(name, SKILLS[name][1])

    def _result(self, name, code):
        result = SKILLS[name][0].Result()
        # NavigateToPose belongs to Nav2 and has its own result fields.
        if hasattr(result, 'outcome'):
            result.outcome.code = code
            result.outcome.message = f'mock {name}'
        return result


def main():
    rclpy.init()
    executor = MultiThreadedExecutor(num_threads=2 * len(SKILLS))
    executor.add_node(MockSkills())
    try:
        executor.spin()
    except (KeyboardInterrupt, ExternalShutdownException):
        pass


if __name__ == '__main__':
    main()
