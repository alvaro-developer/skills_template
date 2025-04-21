#include "../include/agv_hi/agv_input.h"
#include <agv_msgs/AGVConfig.h>

ros::Publisher agv_config_pub_;

int main(int argc, char **argv)
{
    ros::init(argc, argv, "agv_controller_input");
    ros::NodeHandle nh;
    
    agv_controller_input input(nh);
    ros::Rate loop_rate(10);
    agv_config_pub_ = nh.advertise<agv_msgs::AGVConfig>("tx/Config", 1);
    
    bool fake_controller;
    nh.getParam("agv_controller_input/fake_controller",fake_controller);

    while (ros::ok())
    {
        input.velAbs2velRel();
        if(fake_controller)
        {
            input.publishTransform(loop_rate.expectedCycleTime());
        } 
        ros::spinOnce();
        loop_rate.sleep();
    }

    return 0;
}