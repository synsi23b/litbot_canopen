#!/bin/zsh

echo "Velocity PID for Node $1\nP: $2 I: $3 D: $4\n"

ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x2010, subindex: 0, data: $2}"
ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x2011, subindex: 0, data: $3}"
ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x2012, subindex: 0, data: $4}"