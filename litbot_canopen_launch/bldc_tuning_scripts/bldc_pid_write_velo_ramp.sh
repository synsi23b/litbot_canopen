#!/bin/zsh

echo "Velocity Ramp for Node $1\nRamp: $2\n"

ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 6, nodeid: $1, index: 0x2013, subindex: 0, data: $2}"