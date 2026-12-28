cmake_minimum_required(VERSION 3.8)
project(robot_news_cpp)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(example_interfaces REQUIRED)

# Publisher
add_executable(robot_news_station src/robot_news_station.cpp)
ament_target_dependencies(robot_news_station rclcpp std_msgs)

# Subscriber
add_executable(smartphone src/smartphone.cpp)
ament_target_dependencies(smartphone rclcpp std_msgs)

# Instalar ejecutables
install(TARGETS
  robot_news_station
  smartphone
  DESTINATION lib/${PROJECT_NAME}
)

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


# Servidor de suma
add_executable(
  add_two_ints_server
  src/add_two_ints_server.cpp
)

ament_target_dependencies(
  add_two_ints_server
  rclcpp
  example_interfaces
)

# Cliente de suma
add_executable(
  add_two_ints_client
  src/add_two_ints_client.cpp
)

ament_target_dependencies(
  add_two_ints_client
  rclcpp
  example_interfaces
)

# Instalar los nuevos ejecutables
install(TARGETS
  add_two_ints_server
  add_two_ints_client
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
