cmake_minimum_required(VERSION 3.0.2)
project(agv_connection)

find_package(catkin REQUIRED COMPONENTS
    roscpp
    rospy
    std_msgs
    message_generation
    message_runtime
    agv_msgs
    sensor_msgs
    actionlib_msgs
    actionlib
    tf
    tf2
)

catkin_package(
    CATKIN_DEPENDS message_runtime
)

include_directories(
    ${catkin_INCLUDE_DIRS}
)

add_executable(pr_udp_tx src/pr_udp_tx.cpp include/agv_connection/pr_udp_connector.cpp) 
add_executable(pr_udp_rx src/pr_udp_rx.cpp include/agv_connection/pr_udp_connector.cpp) 
add_executable(pr_udp_close src/pr_udp_close.cpp include/agv_connection/pr_udp_connector.cpp) 
add_dependencies(pr_udp_tx agv_msgs_generate_messages_cpp)
add_dependencies(pr_udp_rx agv_msgs_generate_messages_cpp)
add_dependencies(pr_udp_close agv_msgs_generate_messages_cpp)

target_link_libraries(pr_udp_tx
  ${catkin_LIBRARIES}
)
target_link_libraries(pr_udp_rx
  ${catkin_LIBRARIES}
)
target_link_libraries(pr_udp_close
  ${catkin_LIBRARIES}
)