
#ifndef NODE_LITBOT_STEPPER_DRIVER
#define NODE_LITBOT_STEPPER_DRIVER


#include "canopen_proxy_driver/node_interfaces/node_canopen_proxy_driver.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "litbot_stepper_driver/motor.hpp"
#include "canopen_interfaces/srv/co_target_double.hpp"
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

  static const int MOTOR_COUNT = 3;

protected:
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr handle_init_service[MOTOR_COUNT];
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr handle_halt_service[MOTOR_COUNT];
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr handle_enable_service[MOTOR_COUNT];
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr handle_set_mode_position_service[MOTOR_COUNT];
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr handle_set_mode_velocity_service[MOTOR_COUNT];
  rclcpp::Service<canopen_interfaces::srv::COTargetDouble>::SharedPtr handle_set_target_service[MOTOR_COUNT];
  std::vector<std::shared_ptr<Motor>> _motors;
  double _scaling[MOTOR_COUNT];
public:
  NodeLitbotStepperDriver(NODETYPE * node);

  virtual void init(bool called_from_base) override;
  virtual void configure(bool called_from_base) override;
  virtual void activate(bool called_from_base) override;
  virtual void deactivate(bool called_from_base) override;
  virtual void add_to_master() override;

  virtual double get_speed(int i) { return _motors.at(i)->get_speed(); }

  virtual double get_position(int i) { return _motors.at(i)->get_position(); }

  virtual uint8_t get_status(int i) { return _motors.at(i)->update_local_status(); }

  virtual Motor::Mode get_mode(int i) { return _motors.at(i)->get_mode(); }

  virtual bool set_target(int i, double target) { return _motors.at(i)->set_target(target); }

    /**
   * @brief Method to initialise device
   *
   * Calls Motor402::handleInit function. Brings motor to enabled
   * state and homes it.
   *
   * @param [in] void
   *
   * @return  bool
   * Indicates initialisation procedure result
   */
  bool init_motor(int i);

    /**
   * @brief Method to enable device
   *
   * Calls Motor402::handleInit function. Brings motor to enabled
   * state.
   *
   * @param [in] void
   *
   * @return  bool
   * Indicates initialisation procedure result
   */
  bool enable_motor(int i);


    /**
   * @brief Method to halt device
   *
   * Calls Motor402::handleHalt function. Calls Quickstop. Resulting
   * Motor state depends on devices configuration specifically object
   * 0x605A.
   *
   * @param [in] void
   *
   * @return bool
   */
  bool halt_motor(int i);

    /**
   * @brief Method to set profiled velocity mode
   *
   * Calls Motor402::enterModeAndWait with Profiled Velocity Mode as
   * Target Operation Mode. If successful, the motor was transitioned
   * to Profiled Velocity Mode.
   *
   * @param [in] void
   *
   * @return bool
   */
  bool set_mode_velocity(int i);

    /**
   * @brief Method to set profiled position mode
   *
   * Calls Motor402::enterModeAndWait with Profiled Position Mode as
   * Target Operation Mode. If successful, the motor was transitioned
   * to Profiled Position Mode.
   *
   * @param [in] void
   *
   * @return bool
   */
  bool set_mode_position(int i);

  /**
   * @brief Service Callback to initialise device
   *
   * Calls Motor402::handleInit function. Brings motor to enabled
   * state and homes it.
   *
   * @param [in] request
   * @param [out] response
   */
  void handle_init(int i,
    const std_srvs::srv::Trigger::Request::SharedPtr request,
    std_srvs::srv::Trigger::Response::SharedPtr response);
  
  /**
   * @brief Service Callback to enable device
   *
   * Calls Motor402::handleInit function. Brings motor to enabled
   * state.
   *
   * @param [in] request
   * @param [out] response
   */
  void handle_enable(int i,
    const std_srvs::srv::Trigger::Request::SharedPtr request,
    std_srvs::srv::Trigger::Response::SharedPtr response);

  /**
   * @brief Service Callback to halt device
   *
   * Calls Motor402::handleHalt function. Calls Quickstop. Resulting
   * Motor state depends on devices configuration specifically object
   * 0x605A.
   *
   * @param [in] request
   * @param [out] response
   */
  void handle_halt(int i,
    const std_srvs::srv::Trigger::Request::SharedPtr request,
    std_srvs::srv::Trigger::Response::SharedPtr response);

  /**
   * @brief Service Callback to set profiled position mode
   *
   * Calls Motor402::enterModeAndWait with Profiled Position Mode as
   * Target Operation Mode. If successful, the motor was transitioned
   * to Profiled Position Mode.
   *
   * @param [in] request
   * @param [out] response
   */
  void handle_set_mode_position(int i,
    const std_srvs::srv::Trigger::Request::SharedPtr request,
    std_srvs::srv::Trigger::Response::SharedPtr response);

  /**
   * @brief Service Callback to set profiled velocity mode
   *
   * Calls Motor402::enterModeAndWait with Profiled Velocity Mode as
   * Target Operation Mode. If successful, the motor was transitioned
   * to Profiled Velocity Mode.
   *
   * @param [in] request
   * @param [out] response
   */
  void handle_set_mode_velocity(int i,
    const std_srvs::srv::Trigger::Request::SharedPtr request,
    std_srvs::srv::Trigger::Response::SharedPtr response);

  void handle_set_target(int i,
    const canopen_interfaces::srv::COTargetDouble::Request::SharedPtr request,
    canopen_interfaces::srv::COTargetDouble::Response::SharedPtr response);

};

#endif