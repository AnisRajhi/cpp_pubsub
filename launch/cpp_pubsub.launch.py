from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    return LaunchDescription([
        # Publisher node
        Node(
            package='cpp_pubsub',          # package name
            executable='minimal_publisher',      # executable name from CMake
            name='publisher_node',               # node name in ROS graph
            output='screen'                      # print logs to terminal
        ),

        # Subscriber node
        Node(
            package='cpp_pubsub',
            executable='minimal_subscriber',
            name='subscriber_node',
            output='screen'
        )
    ])