# BLDC short tutorial

The motor parameters and mapping between CAN-ID and ros motor name are done in the file
`/config/*project*/bus.yml`

The one_bldc_test file contains comments on the parameters and the default PDO settings you should just copy paste.

The relationship between motor name and robot joint is done in the URDF files when using the CANopen ros control system.
Again, see the example from 
`/urdf/one_bldc_test/motor_joint_mapping.xacro`


## startup

- your bus file is ok
- you rebuild the workspace to generate some binary file that the CANopen Master than loads to find the motors
- your ros position controller contains the correct names
- your can adapter is connected to the PC
- you run the script "setup_candlelight.sh" or "v2_setup_candlelight.sh" to bring up the CAN adapter interface in linux
- using wireshark you can now see the interface is present. 
- If you power up the motors (at least 2 motors, they will talk to each other if theres no master) you can see their traffic in wireshark
- you start the launchfile and the CAN-master should initialize the motors, than the controller manager starts the position controller and you can play from here.
- if the motors don't get found ("waiting for bootup message") than just cycle the motor power off and on once. It should not take longer than a second or so to find the motors. So if nothing starts after the launchfile, powercycle right away usually does the trick.
# CANopen Tests

Enable launch tests with --cmake-args -DCANOPEN_ENABLED.
They can only be run on devices that have vcan0 enabled.
