#ifndef LITBOT_STEPPER_DRIVER__LIFECYCLE_STEPPER_DRIVER_HPP_
#define LITBOT_STEPPER_DRIVER__LIFECYCLE_STEPPER_DRIVER_HPP_

#include "litbot_stepper_driver/node_interfaces/node_litbot_stepper_driver.hpp"
#include "canopen_core/driver_node.hpp"

class LifecycleStepperDriver : public ros2_canopen::LifecycleCanopenDriver
{
  std::shared_ptr<NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>> node_litbot_stepper_driver_;
public:
  LifecycleStepperDriver(rclcpp::NodeOptions node_options = rclcpp::NodeOptions());
};

#endif