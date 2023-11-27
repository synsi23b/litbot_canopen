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

  for(int i = 0; i < MOTOR_COUNT; ++i)
  {
    handle_init_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/init_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_init, this, i,
        std::placeholders::_1, std::placeholders::_2));
    
    handle_enable_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/enable_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_enable, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_halt_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/halt_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_halt, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_mode_position_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/position_mode_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_set_mode_position, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_mode_velocity_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/velocity_mode_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_set_mode_velocity, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_target_service[i] = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
      std::string(this->node_->get_name()).append("/target_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp::Node>::handle_set_target, this, i,
        std::placeholders::_1, std::placeholders::_2));
  }
}

template <>
void NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::init(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp_lifecycle::LifecycleNode>::init(false);
//   publish_joint_state =
//     this->node_->create_publisher<sensor_msgs::msg::JointState>("~/joint_states", 10);

  for(int i = 0; i < MOTOR_COUNT; ++i)
  {
    handle_init_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/init_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_init, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_enable_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/enable_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_enable, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_halt_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/halt_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_halt, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_mode_position_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/position_mode_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_position, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_mode_velocity_service[i] = this->node_->create_service<std_srvs::srv::Trigger>(
      std::string(this->node_->get_name()).append("/velocity_mode_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_set_mode_velocity, this, i,
        std::placeholders::_1, std::placeholders::_2));

    handle_set_target_service[i] = this->node_->create_service<canopen_interfaces::srv::COTargetDouble>(
      std::string(this->node_->get_name()).append("/target_").append(std::to_string(i + 1)).c_str(),
      std::bind(
        &NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::handle_set_target, this, i,
        std::placeholders::_1, std::placeholders::_2));
  }
}

template <>
void NodeLitbotStepperDriver<rclcpp_lifecycle::LifecycleNode>::configure(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp_lifecycle::LifecycleNode>::configure(false);

  for(int i = 0; i < 3; ++i)
  {
    std::optional<double> scale_pos_to_dev;
    try
    {
      std::string paramname = "scale_pos_to_dev_";
      paramname.append(std::to_string(i + 1));
      scale_pos_to_dev = std::optional(this->config_[paramname].as<double>());
    }
    catch (...)
    {
    }
    _scaling[i] = scale_pos_to_dev.value_or(4096.0 / 2.0 / 3.141);
  }

  RCLCPP_INFO(
    this->node_->get_logger(),
    "scale_pos_to_dev_1 %f\nscale_pos_to_dev_2 %f\nscale_pos_to_dev_3 %f\n",
    _scaling[0], _scaling[1], _scaling[2]);
}

template <>
void NodeLitbotStepperDriver<rclcpp::Node>::configure(bool called_from_base)
{
  NodeCanopenProxyDriver<rclcpp::Node>::configure(false);

  for(int i = 0; i < 3; ++i)
  {
    std::optional<double> scale_pos_to_dev;
    try
    {
      std::string paramname = "scale_pos_to_dev_";
      paramname.append(std::to_string(i + 1));
      scale_pos_to_dev = std::optional(this->config_[paramname].as<double>());
    }
    catch (...)
    {
    }
    _scaling[i] = scale_pos_to_dev.value_or(4096.0 / 2.0 / 3.141);
  }

  RCLCPP_INFO(
    this->node_->get_logger(),
    "scale_pos_to_dev_1 %f\nscale_pos_to_dev_2 %f\nscale_pos_to_dev_3 %f\n",
    _scaling[0], _scaling[1], _scaling[2]);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::activate(bool called_from_base)
{
  NodeCanopenProxyDriver<NODETYPE>::activate(false);
  //_motors.at(i)->registerDefaultModes();
  //_motors.at(i)->set_diagnostic_status_msgs(this->diagnostic_collector_, this->diagnostic_enabled_);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::deactivate(bool called_from_base)
{
  //RCLCPP_INFO(this->node_->get_logger(), "Deactivate LitStepperDriver\n");
  // for(int i = 0; i < _motors.size(); ++i)
  // {
  //   halt_motor(i);
  //   // if(halt_motor(i))
  //   //   RCLCPP_INFO(this->node_->get_logger(), "Disabled motor %d\n", i+1);
  //   // else
  //   //   RCLCPP_INFO(this->node_->get_logger(), "Failed to disabled motor %d\n", i+1);
  // }

  NodeCanopenProxyDriver<NODETYPE>::deactivate(false);
  //timer_->cancel();
}


template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::add_to_master()
{
  NodeCanopenProxyDriver<NODETYPE>::add_to_master();
  _motors.resize(3);
  for(int i = 0; i < 3; ++i)
  {
    _motors[i] = std::make_shared<Motor>(this->lely_driver_, i);
    _motors.at(i)->set_scaling(_scaling[i]);
  }
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_init(int i,
  const std_srvs::srv::Trigger::Request::SharedPtr request,
  std_srvs::srv::Trigger::Response::SharedPtr response)
{
  response->success = init_motor(i);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_enable(int i,
  const std_srvs::srv::Trigger::Request::SharedPtr request,
  std_srvs::srv::Trigger::Response::SharedPtr response)
{
  response->success = enable_motor(i);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_halt(int i,
  const std_srvs::srv::Trigger::Request::SharedPtr request,
  std_srvs::srv::Trigger::Response::SharedPtr response)
{
  response->success = halt_motor(i);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_set_mode_position(int i,
  const std_srvs::srv::Trigger::Request::SharedPtr request,
  std_srvs::srv::Trigger::Response::SharedPtr response)
{
  response->success = set_mode_position(i);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_set_mode_velocity(int i,
  const std_srvs::srv::Trigger::Request::SharedPtr request,
  std_srvs::srv::Trigger::Response::SharedPtr response)
{
  response->success = set_mode_velocity(i);
}

template <class NODETYPE>
void NodeLitbotStepperDriver<NODETYPE>::handle_set_target(int i,
  const canopen_interfaces::srv::COTargetDouble::Request::SharedPtr request,
  canopen_interfaces::srv::COTargetDouble::Response::SharedPtr response)
{
  RCLCPP_INFO(
    this->node_->get_logger(),
    "set target mot %d -> %f\n", i, request->target);
  response->success = set_target(i, request->target);
}

template <class NODETYPE>
bool NodeLitbotStepperDriver<NODETYPE>::init_motor(int i)
{
  if (this->activated_.load())
  {
    return  _motors.at(i)->home_motor();
  }
  RCLCPP_INFO(this->node_->get_logger(), "Initialisation failed.");
  return false;
}

template <class NODETYPE>
bool NodeLitbotStepperDriver<NODETYPE>::enable_motor(int i)
{
  if (this->activated_.load())
  {
    return  _motors.at(i)->set_enabled(true);
  }
  return false;
}

template <class NODETYPE>
bool NodeLitbotStepperDriver<NODETYPE>::halt_motor(int i)
{
  if (this->activated_.load())
  {
    return _motors.at(i)->set_enabled(false);
  }
  return false;
}

template <class NODETYPE>
bool NodeLitbotStepperDriver<NODETYPE>::set_mode_position(int i)
{
  if (this->activated_.load())
  {
    return _motors.at(i)->set_mode_position();
  }
  return false;
}

template <class NODETYPE>
bool NodeLitbotStepperDriver<NODETYPE>::set_mode_velocity(int i)
{
  if (this->activated_.load())
  {
    return _motors.at(i)->set_mode_velocity();
  }
  return false;
}

#endif