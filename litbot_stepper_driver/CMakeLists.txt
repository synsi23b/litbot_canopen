cmake_minimum_required(VERSION 3.8)
project(litbot_stepper_driver)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    # add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_ros REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(rclcpp_components REQUIRED)
find_package(canopen_core REQUIRED)
find_package(canopen_interfaces REQUIRED)
find_package(canopen_base_driver REQUIRED)
find_package(canopen_proxy_driver REQUIRED)
find_package(lely_core_libraries REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)

set(dependencies
rclcpp
rclcpp_components
rclcpp_lifecycle
lifecycle_msgs
canopen_core
canopen_interfaces
canopen_base_driver
canopen_proxy_driver
lely_core_libraries
sensor_msgs
std_msgs
std_srvs
)

# Functionality library
add_library(node_litbot_stepper_driver
src/node_interfaces/node_litbot_stepper_driver.cpp
)
target_compile_features(node_litbot_stepper_driver PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17
target_compile_options(node_litbot_stepper_driver PUBLIC -Wl,--no-undefined)
target_include_directories(node_litbot_stepper_driver PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
$<INSTALL_INTERFACE:include>)

ament_target_dependencies(
node_litbot_stepper_driver
${dependencies}
)

# Lifecycle driver
add_library(lifecycle_stepper_driver
src/lifecycle_stepper_driver.cpp
)
target_compile_features(lifecycle_stepper_driver PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17
target_compile_options(lifecycle_stepper_driver PUBLIC -Wl,--no-undefined)
target_include_directories(lifecycle_stepper_driver PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
$<INSTALL_INTERFACE:include>)

target_link_libraries(lifecycle_stepper_driver
node_litbot_stepper_driver
)
ament_target_dependencies(
lifecycle_stepper_driver
${dependencies}
)
# Causes the visibility macros to use dllexport rather than dllimport,
# which is appropriate when building the dll but not consuming it.
target_compile_definitions(lifecycle_stepper_driver PRIVATE "CANOPEN_STEPPER_DRIVER_BUILDING_LIBRARY")

rclcpp_components_register_nodes(lifecycle_stepper_driver "litbot_canopen::LifecycleStepperDriver")
set(node_plugins "${node_plugins}litbot_canopen::LifecycleStepperDriver;$<TARGET_FILE:lifecycle_stepper_driver >\n")


# Non lifecycle driver
add_library(stepper_driver
src/stepper_driver.cpp
)
target_compile_features(stepper_driver PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17
target_compile_options(stepper_driver PUBLIC -Wl,--no-undefined)
target_include_directories(stepper_driver PUBLIC
$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
$<INSTALL_INTERFACE:include>)
target_link_libraries(stepper_driver
node_litbot_stepper_driver
)

ament_target_dependencies(
stepper_driver
${dependencies}
)

# Causes the visibility macros to use dllexport rather than dllimport,
# which is appropriate when building the dll but not consuming it.
target_compile_definitions(stepper_driver PRIVATE "CANOPEN_STEPPER_DRIVER_BUILDING_LIBRARY")

rclcpp_components_register_nodes(stepper_driver "litbot_canopen::StepperDriver")
set(node_plugins "${node_plugins}litbot_canopen::StepperDriver;$<TARGET_FILE:stepper_driver >\n")

install(
DIRECTORY include/
DESTINATION include
)

install(
TARGETS lifecycle_stepper_driver stepper_driver node_litbot_stepper_driver
EXPORT export_${PROJECT_NAME}
ARCHIVE DESTINATION lib
LIBRARY DESTINATION lib
RUNTIME DESTINATION bin
)

if(BUILD_TESTING)
endif()

ament_export_include_directories(
include
)
ament_export_libraries(
lifecycle_stepper_driver
stepper_driver
node_litbot_stepper_driver
)
ament_export_targets(
export_${PROJECT_NAME}
)

ament_package()