#ifndef LITBOT_STEPPER_DRIVER__STEPPER_DRIVER_HPP_
#define LITBOT_STEPPER_DRIVER__STEPPER_DRIVER_HPP_

#include "litbot_stepper_driver/node_interfaces/node_litbot_stepper_driver.hpp"
#include "canopen_core/driver_node.hpp"

namespace litbot_canopen{
class StepperDriver : public ros2_canopen::CanopenDriver
{
  std::shared_ptr<NodeLitbotStepperDriver<rclcpp::Node>> _node_litbot_stepper_driver;
public:
  StepperDriver(rclcpp::NodeOptions node_options = rclcpp::NodeOptions());

  virtual bool reset_node_nmt_command()
  {
    return _node_litbot_stepper_driver->reset_node_nmt_command();
  }

  virtual bool start_node_nmt_command()
  {
    return _node_litbot_stepper_driver->start_node_nmt_command();
  }

  virtual bool tpdo_transmit(ros2_canopen::COData & data)
  {
    return _node_litbot_stepper_driver->tpdo_transmit(data);
  }

  virtual bool sdo_write(ros2_canopen::COData & data)
  {
    return _node_litbot_stepper_driver->sdo_write(data);
  }

  virtual bool sdo_read(ros2_canopen::COData & data)
  {
    return _node_litbot_stepper_driver->sdo_read(data);
  }

  void register_nmt_state_cb(std::function<void(canopen::NmtState, uint8_t)> nmt_state_cb)
  {
    _node_litbot_stepper_driver->register_nmt_state_cb(nmt_state_cb);
  }

  void register_rpdo_cb(std::function<void(ros2_canopen::COData, uint8_t)> rpdo_cb)
  {
    _node_litbot_stepper_driver->register_rpdo_cb(rpdo_cb);
  }

  double get_speed(int i) { return _node_litbot_stepper_driver->get_speed(i); }

  double get_position(int i) { return _node_litbot_stepper_driver->get_position(i); }

  uint8_t get_status(int i) { return _node_litbot_stepper_driver->get_status(i); }

  Motor::Mode get_mode(int i) { return _node_litbot_stepper_driver->get_mode(i); }

  bool init_motor(int i) { return _node_litbot_stepper_driver->init_motor(i); }

  bool halt_motor(int i) { return _node_litbot_stepper_driver->halt_motor(i); }

  bool set_mode_position(int i) { return _node_litbot_stepper_driver->set_mode_position(i); }

  bool set_mode_velocity(int i) { return _node_litbot_stepper_driver->set_mode_velocity(i); }

  bool set_target(int i, double target) { return _node_litbot_stepper_driver->set_target(i, target); }
};
}
#endif