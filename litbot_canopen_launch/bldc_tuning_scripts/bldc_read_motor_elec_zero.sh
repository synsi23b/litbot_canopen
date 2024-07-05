#!/bin/bash

echo "electrical zero point"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x3081, subindex: 0}"