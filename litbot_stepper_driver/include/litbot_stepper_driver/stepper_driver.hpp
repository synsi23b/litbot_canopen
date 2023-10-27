#ifndef LITBOT_STEPPER_DRIVER__STEPPER_DRIVER_HPP_
#define LITBOT_STEPPER_DRIVER__STEPPER_DRIVER_HPP_

#include "litbot_stepper_driver/node_interfaces/node_litbot_stepper_driver.hpp"
#include "canopen_core/driver_node.hpp"

class StepperDriver : public ros2_canopen::CanopenDriver
{
  std::shared_ptr<NodeLitbotStepperDriver<rclcpp::Node>> node_litbot_stepper_driver_;
public:
  StepperDriver(rclcpp::NodeOptions node_options = rclcpp::NodeOptions());
};

#endif