#!/bin/zsh

echo "Limits for Node $1\nVoltage: $2 Velocity: $3 Current: $4\n"

ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 6, nodeid: $1, index: 0x2001, subindex: 0, data: $2}"
ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 6, nodeid: $1, index: 0x2002, subindex: 0, data: $3}"
ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 6, nodeid: $1, index: 0x2003, subindex: 0, data: $4}"