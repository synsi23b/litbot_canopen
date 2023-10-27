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
#include "litbot_stepper_driver/visibility_control.h"
#include "canopen_interfaces/msg/co_data.hpp"
#include "hardware_interface/handle.hpp"
#include "hardware_interface/hardware_info.hpp"
#include "hardware_interface/system_interface.hpp"
#include "hardware_interface/types/hardware_interface_return_values.hpp"
#include "rclcpp/executors.hpp"
#include "rclcpp/macros.hpp"
#include "rclcpp_lifecycle/state.hpp"

constexpr double kResponseOk = 1.0;
constexpr double kResponseFail = 0.0;

struct MotorTriggerCommand
{
  double ons_cmd{std::numeric_limits<double>::quiet_NaN()};
  double resp{std::numeric_limits<double>::quiet_NaN()};

  bool is_commanded()
  {
    bool tmp = !std::isnan(ons_cmd);
    ons_cmd = std::numeric_limits<double>::quiet_NaN();
    return tmp;
  }

  void set_response(bool response) { resp = response ? kResponseOk : kResponseFail; }
};

struct MotorTarget : public MotorTriggerCommand
{
  double position_value;
  //double velocity_value;
  //double torque_value;
};

struct MotorData
{
  // feedback
  double actual_position;
  double actual_speed;
  double voltage;

  // basic control
  MotorTriggerCommand init;
  MotorTriggerCommand halt;
  //MotorTriggerCommand recover;

  // mode control
  MotorTriggerCommand position_mode;
  //MotorTriggerCommand velocity_mode;
  //MotorTriggerCommand cyclic_velocity_mode;
  //MotorTriggerCommand cyclic_position_mode;
  //MotorTriggerCommand torque_mode;
  //MotorTriggerCommand interpolated_position_mode;

  // setpoint
  MotorTarget target;
};

struct NodeData
{
  MotorData _motors[3];

  //   tpdo_subscriber = this->node_->create_subscription<canopen_interfaces::msg::COData>(
  //   std::string(this->node_->get_name()).append("/tpdo").c_str(), 10,
  //   std::bind(&NodeCanopenProxyDriver<rclcpp::Node>::on_tpdo, this, std::placeholders::_1));

  // rpdo_publisher = this->node_->create_publisher<canopen_interfaces::msg::COData>(
  //   std::string(this->node_->get_name()).append("/rpdo").c_str(), 10);
};

class Motor
{
public:
  Motor(){}

  double get_speed() const 
  { 
    //return (double)this->driver->universal_get_value<int32_t>(0x606C, 0);
    return 0.0;
  }
  double get_position() const
  {
    //return (double)this->driver->universal_get_value<int32_t>(0x6064, 0);
    return 0.0;
  }
  int16_t getMode() const
  {
    //return (double)this->driver->universal_get_value<int32_t>(0x6064, 0);
    return 0;
  }
};

//using namespace ros2_canopen;

class LitbotStepperDriver : public hardware_interface::SystemInterface
{
public:
  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  LitbotStepperDriver();
  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  ~LitbotStepperDriver() = default;
  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info);

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state);

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  std::vector<hardware_interface::StateInterface> export_state_interfaces();

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  std::vector<hardware_interface::CommandInterface> export_command_interfaces();

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state);

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state);

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period);

  LITBOT_STEPPER_DRIVER__VISIBILITY_PUBLIC
  hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period);

protected:
  // can stuff
  std::map<std::string, NodeData> _node_data;



private:
  // void switchModes(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

  // void handleInit(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

  // void handleRecover(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

  // void handleHalt(uint id, const std::shared_ptr<ros2_canopen::Cia402Driver> & driver);

  // void initDeviceContainer();
};

#endif  // LITBOT_STEPPER_DRIVER__MOTOR_HPP_
