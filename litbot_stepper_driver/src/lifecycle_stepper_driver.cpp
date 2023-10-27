#include "litbot_stepper_driver/lifecycle_stepper_driver.hpp"


LifecycleStepperDriver::LifecycleStepperDriver(rclcpp::NodeOptions node_options) : LifecycleCanopenDriver(node_options)
{
    node_litbot_stepper_driver_ = std::make_shared<NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>>(this);
    //node_canopen_proxy_driver_ = std::static_pointer_cast<ros2_canopen::node_interfaces::NodeCanopenProxyDriver>(node_litbot_stepper_driver_);
    node_canopen_driver_ = std::static_pointer_cast<ros2_canopen::node_interfaces::NodeCanopenDriverInterface>(node_litbot_stepper_driver_);
}

#include "rclcpp_components/register_node_macro.hpp"
RCLCPP_COMPONENTS_REGISTER_NODE(LifecycleStepperDriver)
