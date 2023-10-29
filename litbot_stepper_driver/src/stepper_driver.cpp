#include "litbot_stepper_driver/stepper_driver.hpp"


litbot_canopen::StepperDriver::StepperDriver(rclcpp::NodeOptions node_options) : CanopenDriver(node_options)
{
    _node_litbot_stepper_driver = std::make_shared<NodeLitbotStepperDriver<rclcpp::Node>>(this);
    //node_canopen_proxy_driver_ = std::static_pointer_cast<node_interfaces::NodeCanopenProxyDriver>(node_litbot_stepper_driver_);
    node_canopen_driver_ = std::static_pointer_cast<ros2_canopen::node_interfaces::NodeCanopenDriverInterface>(_node_litbot_stepper_driver);
}

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(litbot_canopen::StepperDriver)
