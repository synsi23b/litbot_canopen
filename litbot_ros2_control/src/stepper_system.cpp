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

#include "litbot_ros2_control/stepper_system.hpp"
#include <hardware_interface/types/hardware_interface_type_values.hpp>

namespace
{
auto const kLogger = rclcpp::get_logger("litbot_StepperSystem");
}

const int MOTOR_SIZE = 3;

litbot_ros2_control::StepperSystem::StepperSystem() : canopen_ros2_control::CanopenSystem() {}

hardware_interface::CallbackReturn litbot_ros2_control::StepperSystem::on_init(
  const hardware_interface::HardwareInfo & info)
{
  if (canopen_ros2_control::CanopenSystem::on_init(info) != CallbackReturn::SUCCESS)
  {
    return CallbackReturn::ERROR;
  }

  return CallbackReturn::SUCCESS;
}

void litbot_ros2_control::StepperSystem::initDeviceContainer()
{
  std::string tmp_master_bin = (info_.hardware_parameters["master_bin"] == "\"\"")
                                 ? ""
                                 : info_.hardware_parameters["master_bin"];

  device_container_->init(
    info_.hardware_parameters["can_interface_name"], info_.hardware_parameters["master_config"],
    info_.hardware_parameters["bus_config"], tmp_master_bin);
  auto drivers = device_container_->get_registered_drivers();
  RCLCPP_INFO(kLogger, "Number of registered drivers: '%lu'", device_container_->count_drivers());
  for (auto it = drivers.begin(); it != drivers.end(); it++)
  {
    auto driver = std::static_pointer_cast<litbot_canopen::StepperDriver>(it->second);

    auto nmt_state_cb = [&](canopen::NmtState nmt_state, uint8_t id)
    { canopen_data_[id].nmt_state.set_state(nmt_state); };
    // register callback
    driver->register_nmt_state_cb(nmt_state_cb);

    auto rpdo_cb = [&](ros2_canopen::COData data, uint8_t id)
    { canopen_data_[id].rpdo_data.set_data(data); };
    // register callback
    driver->register_rpdo_cb(rpdo_cb);

    RCLCPP_INFO(
      kLogger, "\nRegistered driver:\n    name: '%s'\n    node_id: '0x%X'",
      it->second->get_node_base_interface()->get_name(), it->first);
  }

  RCLCPP_INFO(device_container_->get_logger(), "Initialisation successful.");
}

hardware_interface::CallbackReturn litbot_ros2_control::StepperSystem::on_configure(
  const rclcpp_lifecycle::State & previous_state)
{
  executor_ = std::make_shared<rclcpp::executors::MultiThreadedExecutor>();
  device_container_ = std::make_shared<ros2_canopen::DeviceContainer>(executor_);
  executor_->add_node(device_container_);

  // threads
  spin_thread_ = std::make_unique<std::thread>(&StepperSystem::spin, this);
  init_thread_ = std::make_unique<std::thread>(&StepperSystem::initDeviceContainer, this);

  // actually wait for init phase to end
  if (init_thread_->joinable())
  {
    init_thread_->join();

    // TODO(livanov93): see how to handle configure once LifecycleCia402Driver is introduced
    /*
    auto drivers = device_container_->get_registered_drivers();
    for (auto it = drivers.begin(); it != drivers.end(); it++) {
        auto d = std::static_pointer_cast<ros2_canopen::LifecycleCia402Driver>(it->second);
        d->configure();
    }
    */
  }
  else
  {
    RCLCPP_ERROR(kLogger, "Could not join init thread!");
    return CallbackReturn::ERROR;
  }
  return CallbackReturn::SUCCESS;
}

std::vector<hardware_interface::StateInterface> litbot_ros2_control::StepperSystem::export_state_interfaces()
{
  std::vector<hardware_interface::StateInterface> state_interfaces;

  // underlying base class export first
  state_interfaces = canopen_ros2_control::CanopenSystem::export_state_interfaces();

  for (uint i = 0; i < info_.joints.size(); i++)
  {
    if (info_.joints[i].parameters.find("node_id") == info_.joints[i].parameters.end())
    {
      // skip adding motor canopen interfaces
      RCLCPP_WARN(kLogger, "Joint %s did not specify param 'node_id' in urdf description", info_.joints[i].name.c_str());
      continue;
    }
    if (info_.joints[i].parameters.find("motor_num") == info_.joints[i].parameters.end())
    {
      // skip adding motor canopen interfaces
      RCLCPP_WARN(kLogger, "Joint %s did not specify param 'motor_num' index (1 .. %d) in urdf description", info_.joints[i].name.c_str(), MOTOR_SIZE);
      continue;
    }
    const uint8_t node_id = static_cast<uint8_t>(std::stoi(info_.joints[i].parameters["node_id"]));
    const uint8_t motor_num = static_cast<uint8_t>(std::stoi(info_.joints[i].parameters["motor_num"]));
    if(motor_num < 1 || motor_num > MOTOR_SIZE)
    {
      RCLCPP_WARN(kLogger, "Joint %s specified motor_num out of bounds index", info_.joints[i].name.c_str());
      continue;
    }
    

    // actual position
    state_interfaces.emplace_back(hardware_interface::StateInterface(
      info_.joints[i].name, hardware_interface::HW_IF_POSITION,
      &motor_data_[node_id].motors[motor_num - 1].actual_position));
    // actual speed
    state_interfaces.emplace_back(hardware_interface::StateInterface(
      info_.joints[i].name, hardware_interface::HW_IF_VELOCITY,
      &motor_data_[node_id].motors[motor_num - 1].actual_speed));
  }

  return state_interfaces;
}

std::vector<hardware_interface::CommandInterface> litbot_ros2_control::StepperSystem::export_command_interfaces()
{
  std::vector<hardware_interface::CommandInterface> command_interfaces;

  // underlying base class export first
  command_interfaces = canopen_ros2_control::CanopenSystem::export_command_interfaces();

  for (uint i = 0; i < info_.joints.size(); i++)
  {
    std::string debugstr;
    for(const auto &it : info_.joints[i].parameters)
    {
      debugstr += it.first + " >> " + it.second + "\n";
    }
    RCLCPP_INFO(kLogger, "\nJoint parameters num %d:\n%s\n", i, debugstr.c_str());

    if (info_.joints[i].parameters.find("node_id") == info_.joints[i].parameters.end())
    {
      // skip adding motor canopen interfaces
      RCLCPP_WARN(kLogger, "Joint %s did not specify param 'node_id' in urdf description", info_.joints[i].name.c_str());
      continue;
    }
    if (info_.joints[i].parameters.find("motor_num") == info_.joints[i].parameters.end())
    {
      // skip adding motor canopen interfaces
      RCLCPP_WARN(kLogger, "Joint %s did not specify param 'motor_num' index (1 .. %d) in urdf description", info_.joints[i].name.c_str(), MOTOR_SIZE);
      continue;
    }
    const uint8_t node_id = static_cast<uint8_t>(std::stoi(info_.joints[i].parameters["node_id"]));
    const uint8_t motor_num = static_cast<uint8_t>(std::stoi(info_.joints[i].parameters["motor_num"]));
    if(motor_num < 1 || motor_num > MOTOR_SIZE)
    {
      RCLCPP_WARN(kLogger, "Joint %s specified motor_num out of bounds index", info_.joints[i].name.c_str());
      continue;
    }

    // target
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, hardware_interface::HW_IF_POSITION,
      &motor_data_[node_id].motors[motor_num - 1].target.pos_value));
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, hardware_interface::HW_IF_VELOCITY,
      &motor_data_[node_id].motors[motor_num - 1].target.vel_value));
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, hardware_interface::HW_IF_EFFORT,
    //   &motor_data_[node_id].target.torque_value));
    // init
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "init_cmd", &motor_data_[node_id].motors[motor_num - 1].init.ons_cmd));
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "init_fbk", &motor_data_[node_id].motors[motor_num - 1].init.resp));

    // halt
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "halt_cmd", &motor_data_[node_id].motors[motor_num - 1].halt.ons_cmd));
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "halt_fbk", &motor_data_[node_id].motors[motor_num - 1].halt.resp));

    // recover
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "recover_cmd", &motor_data_[node_id].motors[motor_num - 1].recover.ons_cmd));
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "recover_fbk", &motor_data_[node_id].motors[motor_num - 1].recover.resp));

    // set position mode
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "position_mode_cmd", &motor_data_[node_id].motors[motor_num - 1].position_mode.ons_cmd));
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "position_mode_fbk", &motor_data_[node_id].motors[motor_num - 1].position_mode.resp));

    // set velocity mode
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "velocity_mode_cmd", &motor_data_[node_id].motors[motor_num - 1].velocity_mode.ons_cmd));
    command_interfaces.emplace_back(hardware_interface::CommandInterface(
      info_.joints[i].name, "velocity_mode_fbk", &motor_data_[node_id].motors[motor_num - 1].velocity_mode.resp));

    // set cyclic velocity mode
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "cyclic_velocity_mode_cmd",
    //   &motor_data_[node_id].cyclic_velocity_mode.ons_cmd));
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "cyclic_velocity_mode_fbk",
    //   &motor_data_[node_id].cyclic_velocity_mode.resp));
    // // set cyclic position mode
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "cyclic_position_mode_cmd",
    //   &motor_data_[node_id].cyclic_position_mode.ons_cmd));
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "cyclic_position_mode_fbk",
    //   &motor_data_[node_id].cyclic_position_mode.resp));
    // set interpolated position mode
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "interpolated_position_mode_cmd",
    //   &motor_data_[node_id].interpolated_position_mode.ons_cmd));
    // command_interfaces.emplace_back(hardware_interface::CommandInterface(
    //   info_.joints[i].name, "interpolated_position_mode_fbk",
    //   &motor_data_[node_id].interpolated_position_mode.resp));
  }

  return command_interfaces;
}

hardware_interface::CallbackReturn litbot_ros2_control::StepperSystem::on_activate(
  const rclcpp_lifecycle::State & previous_state)
{
  return canopen_ros2_control::CanopenSystem::on_activate(previous_state);
}

hardware_interface::CallbackReturn litbot_ros2_control::StepperSystem::on_deactivate(
  const rclcpp_lifecycle::State & previous_state)
{
  return canopen_ros2_control::CanopenSystem::on_deactivate(previous_state);
}

hardware_interface::return_type litbot_ros2_control::StepperSystem::read(
  const rclcpp::Time & time, const rclcpp::Duration & period)
{
  // TODO(anyone): read robot states

  auto ret_val = canopen_ros2_control::CanopenSystem::read(time, period);

  auto drivers = device_container_->get_registered_drivers();

  for (auto it = canopen_data_.begin(); it != canopen_data_.end(); ++it)
  {
    auto motion_controller_driver =
      std::static_pointer_cast<litbot_canopen::StepperDriver>(drivers[it->first]);
    for(int i = 0; i < MOTOR_SIZE; ++i)
    {
      auto* pmd = &(motor_data_[it->first].motors[i]);
      int id = it->first;
      int mot = i + 1;
      // get position
      pmd->actual_position = motion_controller_driver->get_position(i);
      // get speed
      pmd->actual_speed = motion_controller_driver->get_speed(i);
      uint8_t status = motion_controller_driver->get_status(i);
      if(status != pmd->status)
      {
        const char* statebits[6] = { "", "", "", "", "", ""};
        if(status & 0x01)
          statebits[0] = "Enabled";
        uint8_t mode = status & 0xE;
        if(mode == 2)
          statebits[1] = "Homing";
        if(mode == 4)
          statebits[1] = "Position";
        if(mode == 6)
          statebits[1] = "Velocity";
        if(status & 0x10)
          statebits[2] = "Target_reached";
        if(status & 0x20)
          statebits[3] = "ERR_I2C_Pos_sens";
        if(status & 0x40)
          statebits[4] = "ERR_TMC_driver";
        if(status & 0x80)
          statebits[5] = "Not_initialized";
        RCLCPP_INFO(kLogger, "\nBoard %d Motor %d state switched: 0x%02x -> 0x%02x:\n%s %s %s %s %s %s\n", id, mot, pmd->status, status, statebits[0], statebits[1], statebits[2], statebits[3], statebits[4], statebits[5]);
        pmd->status = status;
      }
    }
  }

  return ret_val;
}

hardware_interface::return_type litbot_ros2_control::StepperSystem::write(
  const rclcpp::Time & time, const rclcpp::Duration & period)
{
  auto drivers = device_container_->get_registered_drivers();

  for (auto it = canopen_data_.begin(); it != canopen_data_.end(); ++it)
  {
    // TODO(livanov93): check casting
    auto motion_controller_driver =
      std::static_pointer_cast<litbot_canopen::StepperDriver>(drivers[it->first]);
    // do same as in proxy system first - handle nmt, tpdo, rpdo
    // reset node nmt
    if (it->second.nmt_state.reset_command())
    {
      motion_controller_driver->reset_node_nmt_command();
    }

    // start nmt
    if (it->second.nmt_state.start_command())
    {
      motion_controller_driver->start_node_nmt_command();
    }

    // tpdo data one shot mechanism
    if (it->second.tpdo_data.write_command())
    {
      it->second.tpdo_data.prepare_data();
      motion_controller_driver->tpdo_transmit(it->second.tpdo_data.original_data);
    }

    // initialisation
    handleInit(it->first, motion_controller_driver);

    // halt
    handleHalt(it->first, motion_controller_driver);

    // recover
    //handleRecover(it->first, motion_controller_driver);

    // mode switching
    switchModes(it->first, motion_controller_driver);

    //const uint16_t & mode = motion_controller_driver->get_mode();
    for(int i = 0; i < MOTOR_SIZE; ++i)
    {
      motion_controller_driver->get_status(i);
      auto mode = motion_controller_driver->get_mode(i);
      if(Motor::Mode::mode_position == mode)
      {
        motion_controller_driver->set_target(i, motor_data_[it->first].motors[i].target.pos_value);
      }
      else if(Motor::Mode::mode_velocity == mode)
      {
        motion_controller_driver->set_target(i, motor_data_[it->first].motors[i].target.vel_value);
      }
    }
  }

  return hardware_interface::return_type::OK;
}

void litbot_ros2_control::StepperSystem::switchModes(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver)
{
  for(int i = 0; i < MOTOR_SIZE; ++i)
  {
    if (motor_data_[id].motors[i].position_mode.is_commanded())
    {
      RCLCPP_INFO(kLogger, "\nCall switchModes Position id: %d Mot: %d:\n", id, i);
      motor_data_[id].motors[i].position_mode.set_response(driver->set_mode_position(i));
    }
    if (motor_data_[id].motors[i].velocity_mode.is_commanded())
    {
      RCLCPP_INFO(kLogger, "\nCall switchModes Velocity id: %d Mot: %d:\n", id, i);
      motor_data_[id].motors[i].velocity_mode.set_response(driver->set_mode_velocity(i));
    }
  }

  // if (motor_data_[id].cyclic_position_mode.is_commanded())
  // {
  //   motor_data_[id].cyclic_position_mode.set_response(driver->set_mode_cyclic_position());
  // }


  // if (motor_data_[id].cyclic_velocity_mode.is_commanded())
  // {
  //   motor_data_[id].cyclic_velocity_mode.set_response(driver->set_mode_cyclic_velocity());
  // }

  // if (motor_data_[id].torque_mode.is_commanded())
  // {
  //   motor_data_[id].torque_mode.set_response(driver->set_mode_torque());
  // }

  // if (motor_data_[id].interpolated_position_mode.is_commanded())
  // {
  //   motor_data_[id].interpolated_position_mode.set_response(
  //     driver->set_mode_interpolated_position());
  // }
}

void litbot_ros2_control::StepperSystem::handleInit(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver)
{
  for(int i = 0; i < MOTOR_SIZE; ++i)
  {
    if (motor_data_[id].motors[i].init.is_commanded())
    {
      RCLCPP_INFO(kLogger, "\nCall handleInit id: %d Mot: %d:\n", id, i);
      motor_data_[id].motors[i].init.set_response(driver->init_motor(i));
    }
  }
}

// void litbot_ros2_control::StepperSystem::handleRecover(
//   uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver)
// {
//   for(int i = 0; i < MOTOR_SIZE; ++i)
//   {
//     if (motor_data_[id].motors[i].recover.is_commanded())
//     {
//       RCLCPP_INFO(kLogger, "\nCall handleRecover id: %d Mot: %d:\n", id, i);
//       motor_data_[id].motors[i].recover.set_response(driver->recover_motor(i));
//     }
//   }
// }

void litbot_ros2_control::StepperSystem::handleHalt(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver)
{
  for(int i = 0; i < MOTOR_SIZE; ++i)
  {
    if (motor_data_[id].motors[i].halt.is_commanded())
    {
      RCLCPP_INFO(kLogger, "\nCall handleHalt id: %d Mot: %d:\n", id, i);
      motor_data_[id].motors[i].halt.set_response(driver->halt_motor(i));
    }
  }
}

#include "pluginlib/class_list_macros.hpp"

PLUGINLIB_EXPORT_CLASS(litbot_ros2_control::StepperSystem, hardware_interface::SystemInterface)
