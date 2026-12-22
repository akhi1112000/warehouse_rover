from launch import LaunchDescription
from launch_ros.actions import Node
import os
from ament_index_python.packages import get_package_share_directory


def generate_launch_description():

        shelves_file = os.path.join(get_package_share_directory('rover_mission'), 'config', 'shelves.yaml')
        rover_server = Node(
            package='rover_mission',
            executable='rover_action',
            parameters=[{'use_sim_time':True},shelves_file],
            output='screen',
        )


        rover_client = Node(
            package='rover_mission',
            executable='rover_client',
            output='screen',

        )
                


        return LaunchDescription([
            rover_server,
            rover_client
        ])