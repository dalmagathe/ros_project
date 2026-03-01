cmake_minimum_required(VERSION 3.8)
project(ros_project)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
# uncomment the following section in order to fill in
# further dependencies manually.
# find_package(<dependency> REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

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

# Messages & Services
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/PatrolStatus.msg"
  "srv/TogglePause.srv"
  "srv/ToggleResetPosition.srv"
)

ament_export_dependencies(rosidl_default_runtime)

# Executables
add_executable(waypoint_publisher src/waypoint_publisher.cpp)
ament_target_dependencies(waypoint_publisher rclcpp geometry_msgs)

add_executable(motion_node src/motion_node.cpp)
ament_target_dependencies(motion_node rclcpp geometry_msgs)

add_executable(patrol_controller src/patrol_controller.cpp)
ament_target_dependencies(patrol_controller rclcpp geometry_msgs)

# Link custom interfaces
rosidl_target_interfaces(waypoint_publisher
  ${PROJECT_NAME} "rosidl_typesupport_cpp")

rosidl_target_interfaces(motion_node
  ${PROJECT_NAME} "rosidl_typesupport_cpp")

rosidl_target_interfaces(patrol_controller
  ${PROJECT_NAME} "rosidl_typesupport_cpp")

# Install
install(TARGETS
  waypoint_publisher
  motion_node
  patrol_controller
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY config
  DESTINATION share/${PROJECT_NAME}
)

ament_package()