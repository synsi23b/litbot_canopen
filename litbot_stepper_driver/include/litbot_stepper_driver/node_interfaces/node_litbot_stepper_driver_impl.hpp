#ifndef NODE_LITBOT_STEPPER_DRIVER_IMPL_HPP_
#define NODE_LITBOT_STEPPER_DRIVER_IMPL_HPP_

#include "litbot_stepper_driver/node_interfaces/node_litbot_stepper_driver.hpp"
#include <optional>

using namespace ros2_canopen::node_interfaces;

template <class NODETYPE>
NodeLitbotStepperDriver<NODETYPE>::NodeLitbotStepperDriver(NODETYPE * node)
: ros2_canopen::node_interfaces::NodeCanopenProxyDriver<NODETYPE>(node)
{
}

template <>
void NodeLitbotStepperDriver<rclcpp::Node>::init(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp::Node>::init(false);
//   publish_joint_state =
//     this->node_->create_publisher<sensor_msgs::msg::JointState>("~/joint_states", 1);

//   handle_init_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/init").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_init, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_halt_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/halt").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_halt, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_recover_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/recover").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_recover, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_set_mode_position_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/position_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_position, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_set_mode_velocity_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/velocity_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_velocity, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_set_mode_cyclic_velocity_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/cyclic_velocity_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_cyclic_velocity, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_cyclic_position_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/cyclic_position_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_cyclic_position, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_interpolated_position_service =
//     this->node_->create_service<std_srvs::srv::Trigger>(
//       std::string(this->node_->get_name()).append("/interpolated_position_mode").c_str(),
//       std::bind(
//         &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_interpolated_position, this,
//         std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_torque_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/torque_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_mode_torque, this, std::placeholders::_1,
//       std::placeholders::_2));

//   handle_set_target_service = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
//     std::string(this->node_->get_name()).append("/target_1").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_target_1, this, std::placeholders::_1,
//       std::placeholders::_2));
//   handle_set_target_service = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
//     std::string(this->node_->get_name()).append("/target_2").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_target_2, this, std::placeholders::_1,
//       std::placeholders::_2));
//   handle_set_target_service = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
//     std::string(this->node_->get_name()).append("/target_3").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp::Node>::handle_set_target_3, this, std::placeholders::_1,
//       std::placeholders::_2));
}

template <>
void NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::init(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp_lifecycle::LifecycleNode>::init(false);
//   publish_joint_state =
//     this->node_->create_publisher<sensor_msgs::msg::JointState>("~/joint_states", 10);

//   handle_init_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/init").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_init, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_halt_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/halt").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_halt, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_recover_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/recover").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_recover, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_position_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/position_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_position, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_velocity_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/velocity_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_velocity, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_cyclic_velocity_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/cyclic_velocity_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_cyclic_velocity, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_cyclic_position_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/cyclic_position_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_cyclic_position, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_interpolated_position_service = this->node_->create_service<
//     std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/interpolated_position_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_interpolated_position,
//       this, std::placeholders::_1, std::placeholders::_2));

//   handle_set_mode_torque_service = this->node_->create_service<std_srvs::srv::Trigger>(
//     std::string(this->node_->get_name()).append("/torque_mode").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_torque, this,
//       std::placeholders::_1, std::placeholders::_2));

//   handle_set_target_service = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
//     std::string(this->node_->get_name()).append("/target").c_str(),
//     std::bind(
//       &NodeCanopen402Driver<rclcpp_lifecycle::LifecycleNode>::handle_set_target, this,
//       std::placeholders::_1, std::placeholders::_2));
}

template <>
void NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::configure(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp_lifecycle::LifecycleNode>::configure(false);
  std::optional<double> scale_pos_to_dev[3];

  try
  {
    scale_pos_to_dev[0] = std::optional(this->config_["scale_pos_to_dev_1"].as<double>());
  }
  catch (...)
  {
  }
  try
  {
    scale_pos_to_dev[1] = std::optional(this->config_["scale_pos_to_dev_2"].as<double>());
  }
  catch (...)
  {
  }
  try
  {
    scale_pos_to_dev[2] = std::optional(this->config_["scale_pos_to_dev_3"].as<double>());
  }
  catch (...)
  {
  }

  for(int i = 0; i < 3; ++i)
    _scaling[i] = scale_pos_to_dev[i].value_or(651.89888);

  // auto period = this->config_["scale_eff_to_dev"].as<double>();
  // auto period = this->config_["scale_eff_from_dev"].as<double>();
//   _scale_pos_to_dev_ = scale_pos_to_dev.value_or(651.89888);
//   _scale_pos_from_dev_ = scale_pos_from_dev.value_or(0.00153398023938927460651566083378);
//   _scale_vel_to_dev_ = scale_vel_to_dev.value_or(651.89888);
//   _scale_vel_from_dev_ = scale_vel_from_dev.value_or(0.00153398023938927460651566083378);
  //switching_state_ = (ros2_canopen::State402::InternalState)switching_state.value_or(
  //  (int)ros2_canopen::State402::InternalState::Operation_Enable);
  RCLCPP_INFO(
    this->node_->get_logger(),
    "scale_pos_to_dev_1 %f\nscale_pos_to_dev_2 %f\nscale_pos_to_dev_3 %f\n",
    _scaling[0], _scaling[1], _scaling[2]);
}

template <>
void NodeLitbotStepperDriver<rclcpp::Node>::configure(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp::Node>::configure(false);
  std::optional<double> scale_pos_to_dev[3];

  try
  {
    scale_pos_to_dev[0] = std::optional(this->config_["scale_pos_to_dev_1"].as<double>());
  }
  catch (...)
  {
  }
  try
  {
    scale_pos_to_dev[1] = std::optional(this->config_["scale_pos_to_dev_2"].as<double>());
  }
  catch (...)
  {
  }
  try
  {
    scale_pos_to_dev[2] = std::optional(this->config_["scale_pos_to_dev_3"].as<double>());
  }
  catch (...)
  {
  }

  for(int i = 0; i < 3; ++i)
    _scaling[i] = scale_pos_to_dev[i].value_or(651.89888);

  // auto period = this->config_["scale_eff_to_dev"].as<double>();
  // auto period = this->config_["scale_eff_from_dev"].as<double>();
//   _scale_pos_to_dev_ = scale_pos_to_dev.value_or(651.89888);
//   _scale_pos_from_dev_ = scale_pos_from_dev.value_or(0.00153398023938927460651566083378);
//   _scale_vel_to_dev_ = scale_vel_to_dev.value_or(651.89888);
//   _scale_vel_from_dev_ = scale_vel_from_dev.value_or(0.00153398023938927460651566083378);
  //switching_state_ = (ros2_canopen::State402::InternalState)switching_state.value_or(
  //  (int)ros2_canopen::State402::InternalState::Operation_Enable);
  RCLCPP_INFO(
    this->node_->get_logger(),
    "scale_pos_to_dev_1 %f\nscale_pos_to_dev_2 %f\nscale_pos_to_dev_3 %f\n",
    _scaling[0], _scaling[1], _scaling[2]);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::activate(bool called_from_base)
{
  NodeCanopenProxyDriver<NODETYPE>::activate(false);
  for(int i = 0; i < 3; ++i)
  {
    _motors[i]->set_scaling(_scaling[i]);
  }
  //motor_->registerDefaultModes();
  //motor_->set_diagnostic_status_msgs(this->diagnostic_collector_, this->diagnostic_enabled_);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::deactivate(bool called_from_base)
{
  NodeCanopenProxyDriver<NODETYPE>::deactivate(false);
  //timer_->cancel();
}


template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::add_to_master()
{
  NodeCanopenProxyDriver<NODETYPE>::add_to_master();
  _motors.resize(3);
  _motors[0] = std::make_shared<Motor>(this->lely_driver_, 0);
  _motors[1] = std::make_shared<Motor>(this->lely_driver_, 1);
  _motors[2] = std::make_shared<Motor>(this->lely_driver_, 2);
}


#endif