#!/bin/zsh

echo "Reset sensor alignment and offset for Node $1\n\n"

ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x1011, subindex: 4, data: 0x64616F6C}"