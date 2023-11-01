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


class Motor
{
public:
  enum Control {
    disabled = 0x0,
    enabled = 0x1,
    homing = 0x2,
    position_control = 0x4,
    velocity_control = 0x6
  };
  enum State {
    motor_enabled = 0x01,
    motor_homing = 0x02,
    motor_position_ctrl = 0x04,
    motor_velocity_ctrl = 0x06,
    bit_target_reached = 0x10,
  };
  enum Error {
    i2c_com = 0x20,
    tmc_drv = 0x40
  };
  enum Mode {
    mode_homing = 0x02,
    mode_position = 0x04,
    mode_velocity = 0x06
  };
  // class ErrorMsg
  // {
  // public:
  //   ErrorMsg(const char* msg)
  //     : _no_error(msg == NULL)
  //   {
  //     if(msg == NULL)
  //       return;
  //     _msg = msg;
  //   }

  //   const char* c_str() const
  //   {
  //     return _msg.c_str();
  //   }

  //   bool operator()() const 
  //   {
  //     return _no_error;
  //   }
  // private:
  //   std::string _msg;
  //   bool _no_error;
  // };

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

  Mode get_mode() const
  {
    return static_cast<Mode>(_status & 0xE);
  }

  bool target_reached() const
  {
    return _status & uint8_t(State::bit_target_reached);
  }

  double get_touch() const
  {
    // figure out scaling
    return double(_get_touch());
  }

  bool set_target(double val)
  {
    Mode m = get_mode();
    if(m == Mode::mode_position)
    {
      _set_target(val * _scale_pos_to_dev);
      return true;
    }
    if(m == Mode::mode_velocity)
    {
      _set_target(val * _scale_vel_to_dev);
      return true;
    }
    return false;
  }

  bool set_enabled(bool enabled)
  {
    if(enabled)
      _last_control |= uint8_t(Control::enabled);
    else
      _last_control &= ~(uint8_t(Control::enabled));
    _set_control(_last_control);
    return true;
  }

  // enables the motor and starts homing routine
  bool home_motor()
  {
    _last_control = uint8_t(Control::enabled);
    if(!_enter_mode(Control::homing))
    {
      return false;
    }
    // wait for homing finished
    while(true)
    {
      update_local_status();
      if(target_reached())
      {
        return true;
      }
      //sleep
    }
    return false;
  }

  bool homing_finished()
  {
    update_local_status();
    return target_reached();
  }

  // sets control mode to position
  bool set_mode_position()
  {
    _last_control = _last_control & uint8_t(Control::enabled);
    _last_control = _last_control | uint8_t(Control::position_control);
    _set_control(_last_control);
    return true;
  }

  // set control mode to velocity
  bool set_mode_velocity()
  {
    _last_control = _last_control & uint8_t(Control::enabled);
    _last_control = _last_control | uint8_t(Control::velocity_control);
    _set_control(_last_control);
    return true;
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

  bool _enter_mode(Control cont)
  {
    if(cont == Control::homing || cont == Control::position_control || cont == Control::velocity_control)
    {
      _last_control = _last_control & uint8_t(Control::enabled);
      _last_control = _last_control | uint8_t(cont);
      _set_control(_last_control);
    }
    return false;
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

#endif  // LITBOT_STEPPER_DRIVER__MOTOR_HPP_
