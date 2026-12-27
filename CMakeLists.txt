cmake_minimum_required(VERSION 3.8)
project(my_first_pkg)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(hello_node src/hello_node.cpp)
ament_target_dependencies(hello_node rclcpp)
install(TARGETS hello_node
DESTINATION lib/${PROJECT_NAME})

add_executable(new_greet_node src/new_greet_node.cpp)
ament_target_dependencies(new_greet_node rclcpp)
install(TARGETS new_greet_node 
DESTINATION lib/${PROJECT_NAME})

add_executable(timer_node src/timer_node.cpp)
ament_target_dependencies(timer_node rclcpp)
install(TARGETS timer_node
DESTINATION lib/${PROJECT_NAME})

add_executable(speed_monitor_node src/speed_monitor_node.cpp)
ament_target_dependencies(speed_monitor_node rclcpp)
install(TARGETS speed_monitor_node
DESTINATION lib/${PROJECT_NAME})

add_executable(heartbeat_node src/heart_beat_node.cpp)
ament_target_dependencies(heartbeat_node rclcpp)
install(TARGETS heartbeat_node
DESTINATION lib/${PROJECT_NAME})

add_executable(launch_countdown_node src/launch_countdown_node.cpp)
ament_target_dependencies(launch_countdown_node rclcpp)
install(TARGETS launch_countdown_node
DESTINATION lib/${PROJECT_NAME})

add_executable(first_publisher src/first_publisher.cpp)
ament_target_dependencies(first_publisher rclcpp std_msgs)
install(TARGETS first_publisher
DESTINATION lib/${PROJECT_NAME})

add_executable(engine_temperature_pubisher src/engine_temperature_publisher.cpp)
ament_target_dependencies(engine_temperature_pubisher rclcpp std_msgs)
install(TARGETS engine_temperature_pubisher
DESTINATION lib/${PROJECT_NAME})

add_executable(engine_temperature_subscriber src/engine_temperature_subscriber.cpp)
ament_target_dependencies(engine_temperature_subscriber rclcpp std_msgs)
install(TARGETS engine_temperature_subscriber
DESTINATION lib/${PROJECT_NAME})

add_executable(first_subscriber src/first_subscriber.cpp)
ament_target_dependencies(first_subscriber rclcpp std_msgs)
install(TARGETS first_subscriber
DESTINATION lib/${PROJECT_NAME})

add_executable(cooling_controller src/cooling_controller.cpp)
ament_target_dependencies(cooling_controller rclcpp std_msgs)
install(TARGETS cooling_controller
  DESTINATION lib/${PROJECT_NAME}
)


ament_package()
