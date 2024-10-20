#!/bin/zsh

echo "Limits for Node $1\nVelocity: $2\n"
ros2 service call /master/sdo_write canopen_interfaces/srv/COWriteID "{canopen_datatype: 4, nodeid: $1, index: 0x2002, subindex: 0, data: $2}"

echo "5 times Move between points $3 .. $4\n"

function goto_point()
{
#     "layout:
#   dim: []
#   data_offset: 0
# data:
# - -4.5440000000000005"
    echo "Move to $1"
    ros2 topic pub -1 /position_controller/commands std_msgs/msg/Float64MultiArray data:\ \[$1\]\
}

for i in {1..5}
do
   echo "loop $i\n"
   goto_point $3
   sleep 5
   goto_point $4
   sleep 5
done
