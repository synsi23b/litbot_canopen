#!/bin/bash

echo "Store sensor alignment and offset for Node $1\n\n"

ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x1010, subindex: 4, data: 0x65766173}"
