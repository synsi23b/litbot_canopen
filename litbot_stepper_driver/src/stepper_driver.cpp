#include "litbot_stepper_driver/stepper_driver.hpp"


StepperDriver::StepperDriver(rclcpp::NodeOptions node_options) : CanopenDriver(node_options)
{
    node_litbot_stepper_driver_ = std::make_shared<NodeLitbotStepperDriver<rclcpp::Node>>(this);
    //node_canopen_proxy_driver_ = std::static_pointer_cast<node_interfaces::NodeCanopenProxyDriver>(node_litbot_stepper_driver_);
    node_canopen_driver_ = std::static_pointer_cast<ros2_canopen::node_interfaces::NodeCanopenDriverInterface>(node_litbot_stepper_driver_);
}

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(StepperDriver)
