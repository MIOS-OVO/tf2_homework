cmake_minimum_required(VERSION 3.10)
project(tf2_homework)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(turtlesim REQUIRED)

add_executable(static_tf src/static_tf.cpp)
ament_target_dependencies(static_tf rclcpp tf2 tf2_ros geometry_msgs)

add_executable(dynamic_tf src/dynamic_tf.cpp)
ament_target_dependencies(dynamic_tf rclcpp tf2 tf2_ros geometry_msgs turtlesim)

add_executable(listener_tf src/listener_tf.cpp)
ament_target_dependencies(listener_tf rclcpp tf2 tf2_ros)

install(TARGETS static_tf dynamic_tf listener_tf
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
