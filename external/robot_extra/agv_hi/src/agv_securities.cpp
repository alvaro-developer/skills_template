#include <ros/ros.h>
#include <signal.h>
#include <agv_msgs/AGVConfig.h>

void lastConfig(int sig)
{
  // Do some custom action.
  // For example, publish a stop message to some other nodes.
  
  // All the default sigint handler does is call shutdown()
  ros::shutdown();
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "agv_controller_input");
    ros::NodeHandle nh;
    
    ros::Publisher agv_config_pub_ = nh.advertise<agv_msgs::AGVConfig>("tx/Config", 1);

    signal(SIGINT, lastConfig);

    ros::spin();

    return 0;
}