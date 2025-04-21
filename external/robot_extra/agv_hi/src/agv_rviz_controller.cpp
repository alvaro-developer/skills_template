#include "../include/agv_hi/agv_marker.h"

int main(int argc, char** argv)
{
    ros::init(argc, argv, "agv_rviz_controller");
    ros::NodeHandle nh;

    // create an interactive marker server
    interactive_markers::InteractiveMarkerServer server("simple_marker");
    agv_marker input(nh, server);

    ros::Rate loop_rate(10);

    while (ros::ok())
    {
        //input.calculateCosine();
        //input.publishTransform();
        ros::spinOnce();
        loop_rate.sleep();
    }
}