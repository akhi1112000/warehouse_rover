cmake_minimum_required(VERSION 3.8)
project(rover_gazebo)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra)
endif()

set(CMAKE_CXX_STANDARD 17)

find_package(ament_cmake REQUIRED)
find_package(gz_plugin_vendor REQUIRED)
find_package(gz_sim_vendor REQUIRED)
find_package(gz-plugin2 REQUIRED COMPONENTS register)
find_package(gz-sim8 REQUIRED)

# Gazebo plugin: swings the legs and arms of the worker model
add_library(WalkAnimation SHARED src/walk_animation.cpp)
target_link_libraries(WalkAnimation gz-sim8::core gz-plugin2::register)

install(TARGETS WalkAnimation
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY models
  DESTINATION share/${PROJECT_NAME})

ament_package()
