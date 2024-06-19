#!/bin/zsh

echo "Limit Voltage"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 6, nodeid: $1, index: 0x2001, subindex: 0}"
echo "Limit Velocity"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 6, nodeid: $1, index: 0x2002, subindex: 0}"
echo "Limit Current"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 6, nodeid: $1, index: 0x2003, subindex: 0}"