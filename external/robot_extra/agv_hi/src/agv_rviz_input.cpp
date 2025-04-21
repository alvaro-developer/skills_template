/*
    Node used for create a new nav_msgs::Path between markers.
*/
#include "ros/ros.h"
#include <agv_msgs/AGVMarkerPoseArray.h>
#include <nav_msgs/Path.h>
#include <geometry_msgs/PoseStamped.h>
#include <tf2/LinearMath/Quaternion.h>
#include <stdlib.h>     /* abs */

class TrailMarkerToController
{
    public:
        

    TrailMarkerToController(ros::NodeHandle nh_)
    {
        trail_sub_ = nh_.subscribe("agv_rviz_poses", 1000, &TrailMarkerToController::trailMarkerCallBack, this);
        pathpub_ = nh_.advertise<nav_msgs::Path>("Marker_Path", 1000, true);
    } 

    private:
    ros::Subscriber trail_sub_, current_pose_sub_;
    ros::Publisher pathpub_;
    agv_msgs::AGVMarkerPoseArray markerPoses_;

    /*
        Callback for the agv_rviz_poses topic. It reads the topic content and creates
        a loop for each element in it for create a new nav_msgs::Path.
        This will draw lines between the markers in the RVIZ scene
    */
    void trailMarkerCallBack(const agv_msgs::AGVMarkerPoseArray::ConstPtr& msg)
    {   
        nav_msgs::Path newPath;
        newPath.header.frame_id = "world_link";   
        newPath.header.stamp = ros::Time::now();
        for(geometry_msgs::Pose2D markerPose : msg -> poses)
        {
            geometry_msgs::PoseStamped posestamped;
            posestamped.header.stamp = ros::Time::now();
            posestamped.header.frame_id = "world_link";
            posestamped.pose.position.x = markerPose.x;
            posestamped.pose.position.y = markerPose.y;
            posestamped.pose.position.z = 0.0;

            tf2::Quaternion rotToQuat;
            rotToQuat.setRPY(0.0,0.0,markerPose.theta);

            posestamped.pose.orientation.w = rotToQuat.getW();
            posestamped.pose.orientation.x = rotToQuat.getX();
            posestamped.pose.orientation.y = rotToQuat.getY();
            posestamped.pose.orientation.z = rotToQuat.getZ();

            newPath.poses.push_back(posestamped); 

        }
        pathpub_.publish(newPath);
    }
};

int main(int argc, char **argv)
{
  ros::init(argc, argv, "agv_rviz_input");
  ros::NodeHandle nh;
  
  TrailMarkerToController controller(nh);

  ros::spin();

  return 0;
}