// Copyright (c) 2022, StoglRobotics
// Copyright (c) 2022, Stogl Robotics Consulting UG (haftungsbeschränkt) (template)
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

//----------------------------------------------------------------------
/*!\file
 *
 * \author  Lovro Ivanov lovro.ivanov@gmail.com
 * \date    2022-08-01
 *
 */
//----------------------------------------------------------------------

#ifndef LITBOT_STEPPER_DRIVER__MOTOR_HPP_
#define LLITBOT_STEPPER_DRIVER__MOTOR_HPP_

// #include "canopen_402_driver/cia402_driver.hpp"
// #include "canopen_ros2_control/canopen_system.hpp"
// #include "litbot_stepper_driver/visibility_control.h"
#include "canopen_interfaces/msg/co_data.hpp"
// #include "hardware_interface/handle.hpp"
// #include "hardware_interface/hardware_info.hpp"
// #include "hardware_interface/system_interface.hpp"
// #include "hardware_interface/types/hardware_interface_return_values.hpp"
// #include "rclcpp/executors.hpp"
// #include "rclcpp/macros.hpp"
// #include "rclcpp_lifecycle/state.hpp"
#include "canopen_base_driver/lely_driver_bridge.hpp"

// constexpr double kResponseOk = 1.0;
// constexpr double kResponseFail = 0.0;

// struct MotorTriggerCommand
// {
//   double ons_cmd{std::numeric_limits<double>::quiet_NaN()};
//   double resp{std::numeric_limits<double>::quiet_NaN()};

//   bool is_commanded()
//   {
//     bool tmp = !std::isnan(ons_cmd);
//     ons_cmd = std::numeric_limits<double>::quiet_NaN();
//     return tmp;
//   }

//   void set_response(bool response) { resp = response ? kResponseOk : kResponseFail; }
// };

// struct MotorTarget : public MotorTriggerCommand
// {
//   double position_value;
//   //double velocity_value;
//   //double torque_value;
// };

// struct MotorData
// {
//   // feedback
//   double actual_position;
//   double actual_speed;
//   double voltage;

//   // basic control
//   MotorTriggerCommand init;
//   MotorTriggerCommand halt;
//   //MotorTriggerCommand recover;

//   // mode control
//   MotorTriggerCommand position_mode;
//   //MotorTriggerCommand velocity_mode;
//   //MotorTriggerCommand cyclic_velocity_mode;
//   //MotorTriggerCommand cyclic_position_mode;
//   //MotorTriggerCommand torque_mode;
//   //MotorTriggerCommand interpolated_position_mode;

//   // setpoint
//   MotorTarget target;
// };

// struct NodeData
// {
//   MotorData _motors[3];

//   //   tpdo_subscriber = this->node_->create_subscription<canopen_interfaces::msg::COData>(
//   //   std::string(this->node_->get_name()).append("/tpdo").c_str(), 10,
//   //   std::bind(&NodeCanopenProxyDriver<rclcpp::Node>::on_tpdo, this, std::placeholders::_1));

//   // rpdo_publisher = this->node_->create_publisher<canopen_interfaces::msg::COData>(
//   //   std::string(this->node_->get_name()).append("/rpdo").c_str(), 10);
// };

class Motor
{
public:
  enum Control {
    disabled = 0x0,
    disabled_homing = 0x2,
    disabled_position = 0x4,
    disabled_velocity = 0x8,
    enabled = 0x1,
    homing = 0x3,
    position_control = 0x5,
    velocity_control = 0x9
  };
  enum State {
    motor_enabled = 0x01,
    motor_homing = 0x02,
    motor_position_ctrl = 0x04,
    motor_velocity_ctrl = 0x08,
    target_reached = 0x10,
  };
  enum Error {
    i2c_com = 0x20,
    tmc_drv = 0x40
  };

  Motor(std::shared_ptr<ros2_canopen::LelyDriverBridge> driver, uint16_t idx)
  {
    _driver = driver;
    _base_address = 0x2000 + 0x1000 * idx; 
    _touch_idx = idx + 1;
  }

  void set_scaling(double pos2dev)
  {
    _scale_pos_to_dev = pos2dev;
    _scale_pos_from_dev = 1 / pos2dev;
    _scale_vel_to_dev = pos2dev;
    _scale_vel_from_dev = 1 / pos2dev;
  }

  double get_speed() const 
  { 
    return double(_get_speed()) * _scale_vel_from_dev;
  }

  double get_position() const
  {
    return double(_get_position()) * _scale_pos_from_dev;
  }

  void update_local_status()
  {
    _status = _get_status();
  }

  bool has_error() const
  {
    return _status & (uint8_t(Error::i2c_com) | uint8_t(Error::tmc_drv));
  }

  bool is_enabled() const
  {
    return _status & uint8_t(State::motor_enabled);
  }

  bool is_state(State s) const
  {
    return _status & uint8_t(s);
  }

  double get_touch() const
  {
    // figure out scaling
    return double(_get_touch());
  }

  bool set_target(double val)
  {
    if(is_state(State::motor_position_ctrl))
    {
      _set_target(val * _scale_pos_to_dev);
      return true;
    }
    if(is_state(State::motor_velocity_ctrl))
    {
      _set_target(val * _scale_vel_to_dev);
      return true;
    }
    return false;
  }

  void switch_on_off(bool state)
  {
    if(state)
      _last_control |= uint8_t(Control::enabled);
    else
      _last_control &= ~(uint8_t(Control::enabled));
    _set_control(_last_control);
  }

  void start_homing()
  {
    _last_control = uint8_t(Control::enabled);
    _set_control(_last_control | uint8_t(Control::homing));
  }

  void set_mode_position()
  {
    _last_control = _last_control & uint8_t(Control::enabled);
    _last_control = _last_control | uint8_t(Control::disabled_position);
    _set_control(_last_control);
  }

  void set_mode_velocity()
  {
    _last_control = _last_control & uint8_t(Control::enabled);
    _last_control = _last_control | uint8_t(Control::disabled_velocity);
    _set_control(_last_control);
  }
private:
  int16_t _get_speed() const 
  { 
    return _driver->universal_get_value<int16_t>(_base_address+offs_actual_speed, 0);
  }
  int32_t _get_position() const
  {
    return _driver->universal_get_value<int32_t>(_base_address+offs_actual_positon, 0);
  }
  uint8_t _get_status() const
  {
    return _driver->universal_get_value<uint8_t>(_base_address+offs_status_byte, 0);
  }
  uint8_t _get_touch() const
  {
    return _driver->universal_get_value<uint8_t>(0x5000, _touch_idx);
  }

  void _set_target(int32_t val)
  {
    _driver->universal_set_value<int32_t>(_base_address+offs_target, 0, val);
  }

  void _set_control(uint8_t val)
  {
    _driver->universal_set_value<uint8_t>(_base_address+offs_control_byte, 0, val);
  }

  std::shared_ptr<ros2_canopen::LelyDriverBridge> _driver;
  uint16_t _base_address;
  uint16_t _touch_idx;
  uint8_t _last_control;
  uint8_t _status;
  bool _enabled;
  bool _error;
  State _state;

  double _scale_pos_to_dev;
  double _scale_pos_from_dev;
  double _scale_vel_to_dev;
  double _scale_vel_from_dev;

  //const uint16_t offs_basic_config = 0x00;
  //const uint16_t offs_homing_offset = 0x02;
  const uint16_t offs_target = 0x05;
  const uint16_t offs_actual_positon = 0x15;
  const uint16_t offs_actual_speed = 0x16;
  const uint16_t offs_control_byte = 0x17;
  const uint16_t offs_status_byte = 0x18;
};

// //using namespace ros2_canopen;

// class LitbotStepperDriver : public hardware_interface::SystemInterface
// {
// public:
//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   LitbotStepperDriver();
//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   ~LitbotStepperDriver() = default;
//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info);

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state);

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   std::vector<hardware_interface::StateInterface> export_state_interfaces();

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   std::vector<hardware_interface::CommandInterface> export_command_interfaces();

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state);

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state);

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period);

//   LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
//   hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period);

// protected:
//   // can stuff
//   std::map<std::string, NodeData> _node_data;



// private:
//   // void switchModes(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

//   // void handleInit(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

//   // void handleRecover(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

//   // void handleHalt(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

//   // void initDeviceContainer();
// };

#endif  // LITBOT_STEPPER_DRIVER__MOTOR_HPP_
