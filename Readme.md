# Example of ROS 2 Publisher & Subscriber (C++)

This package contains a minimal example of a **ROS 2 C++ publisher** and **subscriber** using `rclcpp` and `std_msgs::msg::String`.  

It is meant as a starting point for learning ROS 2 C++ node structure, CMake configuration, and launch files.

---

## Package Structure
```
minimal_examples/
├── CMakeLists.txt                  # Build instructions (CMake)
├── package.xml                      # ROS 2 package manifest
├── src/
│   ├── publisher_member_function.cpp        # Publisher node implementation
│   └── subscriber_member_function.cpp       # Subscriber node implementation
└── launch/
    └── cpp_pubsub.launch.py    # Launch file to start both nodes
```

---

## Dependencies
This package depends on:
- `rclcpp` — ROS 2 C++ client library
- `std_msgs` — Standard message types
- `ament_cmake` — ROS 2 build system

These are already included in most ROS 2 installations.

---

## Building the Package

1. **Create a workspace** (if you don’t already have one):
   ```bash
   mkdir -p ~/ros2_ws/src
   cd ~/ros2_ws/src
   ```

2. **Clone or copy this package** into the `src` folder:
   ```bash
   git clone https://github.com/yourusername/minimal_examples.git
   ```

3. **Source ROS 2** (replace `jazzy` with your ROS 2 distro):
   ```bash
   source /opt/ros/jazzy/setup.bash
   ```
