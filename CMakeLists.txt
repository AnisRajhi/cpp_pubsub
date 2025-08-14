cmake_minimum_required(VERSION 3.8)
project(cpp_pubsub)

# Enable compiler warnings if using GCC/Clang
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic) # Show all warnings, extra checks, and pedantic mode
endif()

# Find ROS 2 dependencies for this package
find_package(ament_cmake REQUIRED)           # Core ROS 2 build system package
find_package(rclcpp REQUIRED)                # ROS 2 C++ API (Node, Publisher, Subscriber, etc.)
find_package(std_msgs REQUIRED)              # Standard message definitions (String, Int32, etc.)

# Add the publisher executable
add_executable(minimal_publisher src/publisher_member_function.cpp)
ament_target_dependencies(minimal_publisher rclcpp std_msgs)

# Add the subscriber executable
add_executable(minimal_subscriber src/subscriber_member_function.cpp)
ament_target_dependencies(minimal_subscriber rclcpp std_msgs)

# Install executables so `ros2 run` can find them
install(TARGETS
  minimal_publisher
  minimal_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

# Install launch files
install(
  DIRECTORY launch
  DESTINATION share/${PROJECT_NAME}
)


# Macro that finalizes the package setup for ament
ament_package()
