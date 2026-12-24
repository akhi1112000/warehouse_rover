cmake_minimum_required(VERSION 3.8)
project(rover_mission)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_action REQUIRED)
find_package(nav2_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rover_interfaces REQUIRED)

include_directories(include)

add_executable(rover_action src/move_to_shelf_server.cpp)
ament_target_dependencies(rover_action rclcpp rclcpp_action nav2_msgs geometry_msgs rover_interfaces)

add_executable(rover_client src/rover_action_client.cpp)
ament_target_dependencies(rover_client rclcpp rclcpp_action nav2_msgs geometry_msgs rover_interfaces)


install(TARGETS rover_action rover_client

  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY launch config DESTINATION share/${PROJECT_NAME})

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  #ament_add_gtest(test_shelf_utils test/test_shelf_utils.cpp)
  #ament_add_gtest(test_order_queue test/test_order_queue.cpp)
  ament_add_gtest(test_battery_model test/test_battery_model.cpp)
endif()

ament_package()
