#!/bin/zsh

echo "Velocity P"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2010, subindex: 0}"
echo "Velocity I"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2011, subindex: 0}"
echo "Velocity D"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2012, subindex: 0}"
echo "Velocity Ramp"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2013, subindex: 0}"
echo "Velocity TF"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2015, subindex: 0}"

echo "Angle P"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2020, subindex: 0}"
echo "Angle TF"
ros2 service call /master/sdo_read canopen_interfaces/srv/COReadID "{canopen_datatype: 4, nodeid: $1, index: 0x2025, subindex: 0}"