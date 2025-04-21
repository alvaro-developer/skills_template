cmake_minimum_required(VERSION 3.0.2)
project(agv_msgs)

find_package(catkin
  REQUIRED COMPONENTS
    message_generation
    std_msgs
    actionlib_msgs
    geometry_msgs
)

add_message_files(
  DIRECTORY   
    msg
  FILES
    AGVRX.msg
    AGVTX.msg
    AGVSystemInfo.msg
    RX/AGVBattery.msg
    RX/AGVCamera.msg
    RX/AGVConditionError.msg
    RX/AGVControllerError.msg
    RX/AGVInfo.msg
    RX/AGVLaser.msg
    RX/AGVMotorErrors.msg
    RX/AGVOutputError.msg
    RX/AGVSecurity.msg
    TX/AGVElevationControl.msg
    TX/AGVConfig.msg
    TX/AGVNodeControl.msg
    TX/AGVVelocityControl.msg
    AGVMarkerPoseArray.msg
)

add_service_files(
  FILES
  AGVRX_writer.srv
)

add_action_files(
  FILES
  AGVUDP.action
  prueba.action
)

generate_messages(
  DEPENDENCIES
    std_msgs
    actionlib_msgs
    geometry_msgs
)

catkin_package(
    CATKIN_DEPENDS
      message_runtime
      std_msgs
      actionlib_msgs
      geometry_msgs
)

