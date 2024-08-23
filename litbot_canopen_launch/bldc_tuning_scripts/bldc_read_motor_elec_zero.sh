#!/bin/bash

echo "magnet direction"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 2, nodeid: $1, index: 0x3080, subindex: 0}"

echo "electrical zero point"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x3081, subindex: 0}"

echo "motor sensor offset"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 3, nodeid: $1, index: 0x3082, subindex: 0}"