
#ifndef NODE_LITBOT_STEPPER_DRIVER
#define NODE_LITBOT_STEPPER_DRIVER


#include "canopen_proxy_driver/node_interfaces/node_canopen_proxy_driver.hpp"
//#include "sensor_msgs/msg/joint_state.hpp"
//#include "litbot_stepper_driver/motor.hpp"


template <class NODETYPE>
class NodeLitbotStepperDriver : public ros2_canopen::node_interfaces::NodeCanopenProxyDriver<NODETYPE>
{
  static_assert(
    std::is_base_of<rclcpp::Node, NODETYPE>::value ||
      std::is_base_of<rclcpp_lifecycle::LifecycleNode, NODETYPE>::value,
    "NODETYPE must derive from rclcpp::Node or rclcpp_lifecycle::LifecycleNode");

protected:
  // std::shared_ptr<litbot_stepper_driver::Motor> motors_[3];
  // double scale_pos_to_dev_[3];
  // double scale_pos_from_dev_[3];
  // double scale_vel_to_dev_[3];
  // double scale_vel_from_dev_[3];
public:
  NodeLitbotStepperDriver(NODETYPE * node);

  // virtual double get_speed(int i) { return motors_[i]->get_speed() * scale_vel_from_dev_[i]; }

  // virtual double get_position(int i) { return motors_[i]->get_position() * scale_pos_from_dev_[i]; }

  // virtual uint16_t get_mode(int i) { return motors_[i]->getMode(); }
};

#endif