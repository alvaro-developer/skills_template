#include "ros/ros.h"
#include <hardware_interface/joint_command_interface.h>
#include <hardware_interface/joint_state_interface.h>
#include <hardware_interface/posvelacc_command_interface.h>
#include <hardware_interface/robot_hw.h>
#include <controller_manager/controller_manager.h>
#include <sensor_msgs/JointState.h>

#ifndef DEG2RAD
#define DEG2RAD(x) ((x) * 0.017453293)
#endif
// AGV class that sets the agv joints for movement
class AgvRobot : public hardware_interface::RobotHW, public hardware_interface::HardwareInterface
{
public:
  AgvRobot(ros::NodeHandle nh)
  {
    //setting an array with the joint base name
    bool fake_controller;

    std::vector<std::string> joint_names = { "xaxis", "yaxis", "rotaxis" };
    if(nh.getParam("fake_agv_controller/fake_controller",fake_controller))
    {
      joint_names = { "fake_xaxis", "fake_yaxis", "fake_rotaxis" };
    }

    // if (nh.hasParam("fake_agv_controller/fake_controller"))
    // {
    //   ROS_WARN("El parámetro existe");
    //   ROS_INFO_STREAM("El parámetro existe");
    // }
    
    // connect and register the joint state interface
    int joint_cnt = 0;
    for(std::string joint : joint_names)
    {
      hardware_interface::JointStateHandle controller(joint, &pos_[joint_cnt], &vel_[joint_cnt], &eff_[joint_cnt]);
      jnt_state_interface_.registerHandle(controller);  
      joint_cnt++;
    }

    registerInterface(&jnt_state_interface_);

    joint_cnt = 0;
    for(std::string joint : joint_names)
    {
      hardware_interface::JointHandle pos_handle(jnt_state_interface_.getHandle(joint), &cmd_[joint_cnt]);
      jnt_cmd_vel_interface_.registerHandle(pos_handle);
    }

    // connect and register the joint position interface

    registerInterface(&jnt_cmd_vel_interface_);

    //subscriber for read the real robot state for give it to the controller
    js_ = nh.subscribe("joint_state_raw", 1000, &AgvRobot::js_CallBack, this);
  }

  //Function that sets the real positions and velocities to the controlles.
  void read()
  {
    pos_[0] = pos_aux_[0];
    pos_[1] = pos_aux_[1];
    pos_[2] = pos_aux_[2];
    vel_[0] = vel_aux_[0];
    vel_[1] = vel_aux_[1];
    vel_[2] = vel_aux_[2];
  }

  void js_CallBack(const sensor_msgs::JointState::ConstPtr msg)
  {
    pos_aux_[0] = msg->position[0];
    pos_aux_[1] = msg->position[1];
    pos_aux_[2] = DEG2RAD(msg->position[2]);
    vel_aux_[0] = msg->velocity[0];
    vel_aux_[1] = msg->velocity[1];
    vel_aux_[2] = DEG2RAD(msg->velocity[2]);
  }

private:
  hardware_interface::JointStateInterface jnt_state_interface_;
  // the hardware_interface::VelocityJointInterface expects a pose and returns a vel
  hardware_interface::VelocityJointInterface jnt_cmd_vel_interface_;
  ros::Subscriber js_;
  double cmd_[3];
  double pos_[3];
  double pos_aux_[3];
  double vel_[3];
  double vel_aux_[3];
  double eff_[3];
};

int main(int argc, char **argv)
{

  ros::init(argc, argv, "agv_controller");
  ros::NodeHandle nh;
  AgvRobot robot(nh);
  controller_manager::ControllerManager cm(&robot, nh);
  ros::AsyncSpinner spinner(0);
  spinner.start();
  ros::Rate rate(100);

  while (ros::ok())
  {
    robot.read();
    cm.update(ros::Time::now(), rate.expectedCycleTime());
    // robot.write(ros::Time::now(),ros::Duration(0.01));
    rate.sleep();
  }
  spinner.stop();
}