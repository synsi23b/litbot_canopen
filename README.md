# ROS2 Control integration for the custom Litstepper driver

# Building ros2 workspace

During development, it is best to create a separate Workspace for ros2_canopen because building takes quite some time. Than just build and underlay it before building these modules

- Create a new workspace for ros2_canopen `mkdir -p ~/ros2_canopen_ws/src && cd ~/ros2_canopen_ws/src`
- clone ros2_canopen for ros humble `git clone --depth 1 --branch humble https://github.com/ros-industrial/ros2_canopen.git`
- build the workspace `source /opt/ros/humble.bash && cd ~/ros2_canopen_ws && colcon build`
- source the workspace to continue building this module `source ~/ros2_canopen_ws/install/setup.bash`

Now continue creating/building the workspace for this module.

__!! Whenever there is a change to any configuration files in litbot_canopen_launch, the litbot_canopen workspace needs rebuilding for the changes to take effect !!__

- Create the new workspace `mkdir -p ~/litbot_canopen_ws/src && cd ~/litbot_canopen_ws/src`
- clone the repo `git clone https://git.leap-in-time.de/lit-bot/litbot_canopen.git`
- build the workspace `cd ~/litbot_canopen_ws && colcon build`
- source the workspace to launch the ros_control plugins `source ~/litbot_canopen_ws/install/setup.bash`

# Launching Stepper System

To be able to communicate over CAN-bus, first enumerate the USB Adapter. In my case the Device gets detected as `can0`.
After a reboot, we need to run the setup_candlelight.sh script inside the litbot_canopen_launch folder once.
If your can device is different (can1 can2 etc.) when using multiple adatpers, than edit the script.

`~/litbot_canopen_ws/rsc/litbot_canopen_launch/setup_candlelight.sh`

In this we also have to edit the urdf files:
`litbot_canopen_launch/config/litbot_control/robot_controller.urdf.xacro`
