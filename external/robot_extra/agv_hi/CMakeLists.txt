cmake_minimum_required(VERSION 3.0.2)
project(agv_hi)

## Compile as C++11, supported in ROS Kinetic and newer
# add_compile_options(-std=c++11)

## Find catkin macros and libraries
## if COMPONENTS list like find_package(catkin REQUIRED COMPONENTS xyz)
## is used, also find other catkin packages
find_package(catkin REQUIRED COMPONENTS
  roscpp
  rospy
  std_msgs
  message_generation
  controller_interface
  hardware_interface
  sensor_msgs
  controller_manager
  nav_msgs
  agv_msgs
  realtime_tools
  tf
  geometry_msgs
  eigen_conversions
  interactive_markers
  visualization_msgs
  tf2
)

catkin_package(
  CATKIN_DEPENDS message_runtime
#  INCLUDE_DIRS include
#  LIBRARIES agv_hi
#  CATKIN_DEPENDS controller_interface hardware_interface pluginlib roscpp
#  DEPENDS system_lib
)

include_directories(
# include
  ${catkin_INCLUDE_DIRS}
)

# add_executable(${PROJECT_NAME}_agv_controller_dp src/agv_controller_dp.cpp)
# set_target_properties(${PROJECT_NAME}_agv_controller_dp
#   PROPERTIES OUTPUT_NAME agv_controller_dp
#   PREFIX "")
# target_link_libraries(${PROJECT_NAME}_agv_controller_dp ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_agv_controller src/agv_controller.cpp)
set_target_properties(${PROJECT_NAME}_agv_controller
  PROPERTIES OUTPUT_NAME agv_controller
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_agv_controller ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_agv_controller_input src/agv_controller_input.cpp include/agv_hi/agv_input.h)
set_target_properties(${PROJECT_NAME}_agv_controller_input
  PROPERTIES OUTPUT_NAME agv_controller_input
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_agv_controller_input ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_agv_rviz_controller src/agv_rviz_controller.cpp)
set_target_properties(${PROJECT_NAME}_agv_rviz_controller
  PROPERTIES OUTPUT_NAME agv_rviz_controller
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_agv_rviz_controller ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_agv_rviz_input src/agv_rviz_input.cpp)
set_target_properties(${PROJECT_NAME}_agv_rviz_input
  PROPERTIES OUTPUT_NAME agv_rviz_input
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_agv_rviz_input ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_agv_path_planner src/agv_path_planner.cpp)
set_target_properties(${PROJECT_NAME}_agv_path_planner
  PROPERTIES OUTPUT_NAME agv_path_planner
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_agv_path_planner ${catkin_LIBRARIES})

add_executable(${PROJECT_NAME}_borrar src/borrar.cpp)
set_target_properties(${PROJECT_NAME}_borrar
  PROPERTIES OUTPUT_NAME borrar
  PREFIX "")
target_link_libraries(${PROJECT_NAME}_borrar ${catkin_LIBRARIES})