import os
from ament_index_python.packages import get_package_share_directory

from launch.actions import IncludeLaunchDescription,TimerAction

from launch import LaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource



def generate_launch_description():
    descrip_dir = get_package_share_directory('rover_description')
    mission_dir  = get_package_share_directory('rover_mission')


    gazebo = IncludeLaunchDescription(PythonLaunchDescriptionSource(
        os.path.join(descrip_dir, 'launch','gazebo.launch.py')
    ))

    nav2 = IncludeLaunchDescription(PythonLaunchDescriptionSource(
       
        os.path.join(descrip_dir, 'launch','nav2.launch.py')
    ))

    nav2_delay = TimerAction(
                period=5.0,
                actions=[nav2]
            )

    mission = IncludeLaunchDescription(PythonLaunchDescriptionSource(
        os.path.join(mission_dir, 'launch', 'mission.launch.py')
    ))

    mission_delay = TimerAction(
        period=40.0,
        actions=[mission]
    )


    return LaunchDescription([
        gazebo,
        nav2_delay,
        mission_delay
    ])