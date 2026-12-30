import unittest

from action_msgs.msg import GoalStatus
from launch import LaunchDescription
from launch_ros.actions import Node
from launch_testing.actions import ReadyToTest
from nav2_msgs.action import NavigateToPose
import rclpy
from rclpy.action import ActionClient
from serving_interfaces.action import AlignToTarget, DetectObject, HandOver
from serving_interfaces.msg import Outcome

TIMEOUT_S = 10.0


def generate_test_description():
    mock_skills = Node(
        package='serving_mission',
        executable='mock_skills.py',
        parameters=[
            {
                'navigate_to_pose.duration_s': 0.1,
                'detect_object.duration_s': 0.1,
                'align_to_target.duration_s': 0.1,
                'align_to_target.behavior': 'fail',
                'hand_over.behavior': 'hang',
            }
        ],
    )
    return LaunchDescription([mock_skills, ReadyToTest()])


class TestMockSkills(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        rclpy.init()

    @classmethod
    def tearDownClass(cls):
        rclpy.shutdown()

    def setUp(self):
        self.node = rclpy.create_node('test_mock_skills')

    def tearDown(self):
        self.node.destroy_node()

    def wait(self, future):
        rclpy.spin_until_future_complete(self.node, future, timeout_sec=TIMEOUT_S)
        self.assertTrue(future.done(), 'Timed out')
        return future.result()

    def start(self, action_type, name):
        client = ActionClient(self.node, action_type, name)
        self.assertTrue(client.wait_for_server(timeout_sec=TIMEOUT_S))
        goal_handle = self.wait(client.send_goal_async(action_type.Goal()))
        self.assertTrue(goal_handle.accepted)
        return goal_handle

    def test_succeed(self):
        response = self.wait(self.start(DetectObject, 'detect_object').get_result_async())
        self.assertEqual(response.status, GoalStatus.STATUS_SUCCEEDED)
        self.assertEqual(response.result.outcome.code, Outcome.SUCCESS)

    def test_succeed_with_nav2_result(self):
        response = self.wait(self.start(NavigateToPose, 'navigate_to_pose').get_result_async())
        self.assertEqual(response.status, GoalStatus.STATUS_SUCCEEDED)

    def test_fail(self):
        response = self.wait(self.start(AlignToTarget, 'align_to_target').get_result_async())
        self.assertEqual(response.status, GoalStatus.STATUS_ABORTED)
        self.assertEqual(response.result.outcome.code, Outcome.UNREACHABLE)

    def test_hang_until_canceled(self):
        goal_handle = self.start(HandOver, 'hand_over')
        result = goal_handle.get_result_async()
        rclpy.spin_until_future_complete(self.node, result, timeout_sec=0.5)
        self.assertFalse(result.done())
        self.wait(goal_handle.cancel_goal_async())
        response = self.wait(result)
        self.assertEqual(response.status, GoalStatus.STATUS_CANCELED)
        self.assertEqual(response.result.outcome.code, Outcome.CANCELED)
