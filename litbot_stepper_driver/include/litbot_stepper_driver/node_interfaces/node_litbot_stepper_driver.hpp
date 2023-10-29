
#ifndef NODE_LITBOT_STEPPER_DRIVER
#define NODE_LITBOT_STEPPER_DRIVER


#include "canopen_proxy_driver/node_interfaces/node_canopen_proxy_driver.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "litbot_stepper_driver/motor.hpp"
// #include "canopen_interfaces/srv/co_target_double.hpp"
// #include "canopen_interfaces/msg/co_data.hpp"
// #include "canopen_interfaces/srv/co_read.hpp"
// #include "canopen_interfaces/srv/co_write.hpp"

#include <vector>


template <class NODETYPE>
class NodeLitbotStepperDriver : public ros2_canopen::node_interfaces::NodeCanopenProxyDriver<NODETYPE>
{
  static_assert(
    std::is_base_of<rclcpp::Node, NODETYPE>::value ||
      std::is_base_of<rclcpp_lifecycle::LifecycleNode, NODETYPE>::value,
    "NODETYPE must derive from rclcpp::Node or rclcpp_lifecycle::LifecycleNode");

protected:
  std::vector<std::shared_ptr<Motor>> _motors;
  double _scaling[3];
public:
  NodeLitbotStepperDriver(NODETYPE * node);

  virtual void init(bool called_from_base) override;
  virtual void configure(bool called_from_base) override;
  virtual void activate(bool called_from_base) override;
  virtual void deactivate(bool called_from_base) override;
  virtual void add_to_master() override;

  virtual double get_speed(int i) { return _motors.at(i)->get_speed(); }

  virtual double get_position(int i) { return _motors.at(i)->get_position(); }

  virtual bool set_target(int i, double target) { return _motors.at(i)->set_target(target); }
};

#endif