from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument
from launch.substitutions import LaunchConfiguration, PathJoinSubstitution
from launch_ros.actions import Node
from launch_ros.substitutions import FindPackageShare


def generate_launch_description():
    mission_file = PathJoinSubstitution(
        [
            FindPackageShare('serving_mission'),
            'config',
            [LaunchConfiguration('mission'), '.yaml'],
        ]
    )
    return LaunchDescription(
        [
            DeclareLaunchArgument(
                'mission', default_value='cafe', description='Name of a file in config/'
            ),
            Node(
                package='serving_mission',
                executable='mission_server',
                name='mission_server',
                parameters=[mission_file],
                output='screen',
            ),
        ]
    )
