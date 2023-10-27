#ifndef NODE_LITBOT_STEPPER_DRIVER_IMPL_HPP_
#define NODE_LITBOT_STEPPER_DRIVER_IMPL_HPP_

#include "litbot_stepper_driver/node_interfaces/node_litbot_stepper_driver.hpp"


template <class NODETYPE>
NodeLitbotStepperDriver<NODETYPE>::NodeLitbotStepperDriver(NODETYPE * node)
: ros2_canopen::node_interfaces::NodeCanopenProxyDriver<NODETYPE>(node)
{
}


#endif