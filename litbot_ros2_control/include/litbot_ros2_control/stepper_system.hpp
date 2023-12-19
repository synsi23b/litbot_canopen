#ifndef LITBOT_ROS2_CONTROL__STEPPER_SYSTEM_HPP_
#define LITBOT_ROS2_CONTROL__STEPPER_SYSTEM_HPP_

#include "litbot_stepper_driver/stepper_driver.hpp"
#include "canopen_ros2_control/canopen_system.hpp"
#include "litbot_ros2_control/visibility_control.h"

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
  double vel_value;
  double pos_value;
};

struct MotorData
{
  // feedback
  double actual_position;
  double actual_speed;
  uint8_t status;

  // basic control
  MotorTriggerCommand init;
  MotorTriggerCommand halt;
  //MotorTriggerCommand recover;

  // mode control
  MotorTriggerCommand position_mode;
  MotorTriggerCommand velocity_mode;
  // MotorTriggerCommand cyclic_velocity_mode;
  // MotorTriggerCommand cyclic_position_mode;
  // MotorTriggerCommand torque_mode;
  // MotorTriggerCommand interpolated_position_mode;

  // setpoint
  MotorTarget target;
};

struct MotorNodeData
{
  MotorData motors[3];
};

namespace litbot_ros2_control {
class StepperSystem : public canopen_ros2_control::CanopenSystem
{
public:
  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  StepperSystem();
  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  ~StepperSystem() = default;
  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_init(const hardware_interface::HardwareInfo & info);

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_configure(const rclcpp_lifecycle::State & previous_state);

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  std::vector<hardware_interface::StateInterface> export_state_interfaces();

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  std::vector<hardware_interface::CommandInterface> export_command_interfaces();

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_activate(const rclcpp_lifecycle::State & previous_state);

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::CallbackReturn on_deactivate(const rclcpp_lifecycle::State & previous_state);

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::return_type read(const rclcpp::Time & time, const rclcpp::Duration & period);

  LITBOT_ROS2_CONTROL__VISIBILITY_PUBLIC
  hardware_interface::return_type write(const rclcpp::Time & time, const rclcpp::Duration & period);
protected:
  std::map<uint, MotorNodeData> motor_data_;
private:
  void switchModes(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver);

  void handleInit(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver);

  void handleRecover(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver);

  void handleHalt(uint id, const std::shared_ptr<litbot_canopen::StepperDriver> & driver);

  void initDeviceContainer();
};
}
#endif