#include "agv_input.h"
#include <tf2/convert.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_ros/transform_listener.h>
#include <geometry_msgs/TransformStamped.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <agv_msgs/AGVMarkerPoseArray.h>

class agv_marker : public agv_controller_input
{
private:
    geometry_msgs::Pose2D current_pose_;
    agv_msgs::AGVMarkerPoseArray pose_input_;
    ros::Subscriber sub_save_point_button_, sub_show_marker_button_, sub_agv_rviz_poses_, sub_eraser_;
    std::vector<geometry_msgs::Pose> marker_raw_pose_;
    geometry_msgs::Pose marker_current_raw_pose_;
    ros::Publisher marker_pub_;
public:

    agv_marker(ros::NodeHandle nh_, interactive_markers::InteractiveMarkerServer &server) : agv_controller_input()
    {
        //function for init all needed for use the class
        agv_controller_input_marker(nh_);
        sub_save_point_button_ = nh_.subscribe("save_pose_button", 1000, &agv_marker::spbuttonCallback, this);
        sub_show_marker_button_ = nh_.subscribe("show_marker", 1000, &agv_marker::smbuttonCallback, this);
        sub_agv_rviz_poses_ = nh_.subscribe("agv_rviz_poses", 1000, &agv_marker::rvizPoseCallback, this);
        sub_eraser_ = nh_.subscribe("erase_markers", 1000, &agv_marker::eraseMarkersCallback, this);
        marker_pub_ = nh_.advertise<visualization_msgs::Marker>( "trail_marker", 0, true );
        // create an interactive marker server on the topic namespace simple_marker
        visualization_msgs::InteractiveMarker int_marker;

        // create an interactive marker for our server
        int_marker.header.frame_id = "world_link";
        int_marker.header.stamp=ros::Time::now();
        int_marker.name = "my_marker";
        int_marker.description = "AGV controller";
        int_marker.scale = 1.5;
        int_marker.pose.position.z = 0.5;

        // create they marker shape
        visualization_msgs::Marker box_marker;
        box_marker.type = visualization_msgs::Marker::MESH_RESOURCE;
        box_marker.mesh_resource = "package://agv_hi/urdf/AGV-MARKER.stl";
        box_marker.scale.x = 0.001;
        box_marker.scale.y = 0.001;
        box_marker.scale.z = 0.001;
        box_marker.pose.position.z = -0.5;
        box_marker.color.r = 229.0/255.0;
        box_marker.color.g = 114.0/255.0;
        box_marker.color.b = 0.0/255.0;
        box_marker.color.a = 0.7;

        visualization_msgs::Marker arrow;
        arrow.type = visualization_msgs::Marker::MESH_RESOURCE;
        arrow.mesh_resource = "package://aitiip_agv_support/meshes/agv/ARROW.stl";
        arrow.scale.x = 0.001;
        arrow.scale.y = 0.001;
        arrow.scale.z = 0.001;
        arrow.pose.position.z = -0.5;
        arrow.color.r = 50.0/255.0;
        arrow.color.g = 2.0/255.0;
        arrow.color.b = 45.0/255.0;
        arrow.color.a = 1.0;


        // create a non-interactive control which contains the box
        visualization_msgs::InteractiveMarkerControl box_control;
        box_control.always_visible = true;
        box_control.markers.push_back( box_marker );
        box_control.markers.push_back( arrow );

        // add the control to the interactive marker
        int_marker.controls.push_back( box_control );

        // create a control which will move the agv_marker in pan movement type
        visualization_msgs::InteractiveMarkerControl control_pan;
        control_pan.name = "pan_movement";
        control_pan.orientation.w = 0.707;
        control_pan.orientation.x = 0.0;
        control_pan.orientation.y = -0.707;
        control_pan.orientation.z = 0.0;
        control_pan.interaction_mode = visualization_msgs::InteractiveMarkerControl::MOVE_ROTATE;
        control_pan.orientation_mode = visualization_msgs::InteractiveMarkerControl::INHERIT;
        control_pan.always_visible = true;
        // add the control to the interactive marker
        int_marker.controls.push_back(control_pan);    
        
        server.insert(int_marker, boost::bind( &agv_marker::processFeedback, this, _1));
        //server.setCallback( int_marker.name, boost::bind( &agv_marker::processFeedback, this, _1 ));

        // 'commit' changes and send to all clients
        server.applyChanges();
    }

    void eraseMarkersCallback(const std_msgs::Int32::ConstPtr &msg)
    {
        visualization_msgs::Marker markerEraser;

        // Set the frame ID and timestamp.  See the TF tutorials for information on these.
        markerEraser.header.frame_id = "world_link";    
        markerEraser.action = visualization_msgs::Marker::DELETEALL;
        marker_pub_.publish(markerEraser);

        std::vector<geometry_msgs::Pose> marker_raw_pose_aux_;
        for (int i = 0; i < marker_raw_pose_.size(); i++)
        {
            if(i != msg -> data)
            {
                marker_raw_pose_aux_.push_back(marker_raw_pose_[i]);
            }
        }
        marker_raw_pose_.clear();
        for(geometry_msgs::Pose pose_item : marker_raw_pose_aux_)
        {
            marker_raw_pose_.push_back(pose_item);
        }

        saved_pose_pub_.publish(pose_input_);
        
    }

    void rvizPoseCallback(const agv_msgs::AGVMarkerPoseArray::ConstPtr &msg)
    {
        pose_input_.poses.clear();
        pose_input_.poses = msg -> poses;
    }

    void spbuttonCallback(const std_msgs::Bool::ConstPtr &msg)
    {
        static tf::TransformBroadcaster br;
        geometry_msgs::TransformStamped transformStamped;
        if(msg -> data)
        {
            pose_input_.poses.push_back(current_pose_);
            marker_raw_pose_.push_back(marker_current_raw_pose_);
            saved_pose_pub_.publish(pose_input_);

            transformStamped.header.stamp = ros::Time::now();
            transformStamped.child_frame_id = "saving_marker";
            transformStamped.header.frame_id = "world_link";
            
            tf2::Quaternion q;
           
            //tf2::fromMsg(marker_current_raw_pose_.orientation, q);
            //q.setRotation( tf2::Vector3(0, 0, 1), DEG2RAD(marker_current_raw_pose_.) );
            q.setRPY( 0, 0, DEG2RAD(current_pose_.theta));

            transformStamped.transform.translation.x = current_pose_.x;
            transformStamped.transform.translation.y = current_pose_.y;
            transformStamped.transform.translation.z = 0;
            
            transformStamped.transform.rotation.x = q.x();
            transformStamped.transform.rotation.y = q.y();
            transformStamped.transform.rotation.z = q.z();
            transformStamped.transform.rotation.w = q.w();

            transformStamped.header.stamp = ros::Time::now();
            br.sendTransform(transformStamped);

        }
    }

    void smbuttonCallback(const std_msgs::Bool::ConstPtr &msg)
    {
        if(msg -> data)
        {
            static tf::TransformBroadcaster br;
            geometry_msgs::TransformStamped transformStamped;
            int pose_cnt = 0;
            int id_cnt = 0;
            for(geometry_msgs::Pose2D pose : pose_input_.poses)
            {
                //marker that display another marker label
                visualization_msgs::Marker text_marker;
                text_marker.type = visualization_msgs::Marker::TEXT_VIEW_FACING;
                //text_marker.action = visualization_msgs::Marker::ADD;
                text_marker.header.frame_id = "world_link";
                text_marker.text = std::to_string(pose_cnt + 1);
                text_marker.pose.position.x = marker_raw_pose_[pose_cnt].position.x;
                text_marker.pose.position.y = marker_raw_pose_[pose_cnt].position.y;
                text_marker.pose.position.z = 0.2;
                text_marker.pose.orientation = marker_raw_pose_[pose_cnt].orientation;
                text_marker.color.r = 1.0;
                text_marker.color.g = 1.0;
                text_marker.color.b = 1.0;
                text_marker.color.a = 1.0;
                text_marker.scale.x = 1.0;
                text_marker.scale.y = 1.0;
                text_marker.scale.z = 0.25;
                text_marker.id = id_cnt;
                
                marker_pub_.publish(text_marker);

                //marker that it will print in rviz
                visualization_msgs::Marker box_marker;
                box_marker.type = visualization_msgs::Marker::MESH_RESOURCE;
                box_marker.action = visualization_msgs::Marker::ADD;
                box_marker.mesh_resource = "package://agv_hi/urdf/AGV-MARKER.stl"; 
                box_marker.header.frame_id = "world_link";
                box_marker.header.stamp = ros::Time::now();
                box_marker.scale.x = 0.00025;
                box_marker.scale.y = 0.00025;
                box_marker.scale.z = 0.00025;
                box_marker.pose.position.x = marker_raw_pose_[pose_cnt].position.x;
                box_marker.pose.position.y = marker_raw_pose_[pose_cnt].position.y;
                //box_marker.pose.position.z = -0.5;
                box_marker.pose.orientation = marker_raw_pose_[pose_cnt].orientation;
                box_marker.color.r = 52.0/255.0;
                box_marker.color.g = 182.0/255.0;
                box_marker.color.b = 228.0/255.0;
                box_marker.color.a = 0.5;
                box_marker.id = id_cnt + 1;

                marker_pub_.publish(box_marker);
                 
                pose_cnt++;
                id_cnt = id_cnt + 2;
                ROS_WARN_STREAM("Antes del transform");
                transformStamped.header.stamp = ros::Time::now();
                transformStamped.child_frame_id = "marker_generation";
                transformStamped.header.frame_id = "world_link";
                transformStamped.transform.translation.x = box_marker.pose.position.x;
                transformStamped.transform.translation.y = box_marker.pose.position.y;
                transformStamped.transform.translation.z = 0;

                transformStamped.transform.rotation.x = box_marker.pose.orientation.x;
                transformStamped.transform.rotation.y = box_marker.pose.orientation.y;
                transformStamped.transform.rotation.z = box_marker.pose.orientation.z;
                transformStamped.transform.rotation.w = box_marker.pose.orientation.w;

                transformStamped.header.stamp = ros::Time::now();
                br.sendTransform(transformStamped);
                ROS_WARN_STREAM("Depués del transform");

            } 
        }
    }

    void processFeedback(
        const visualization_msgs::InteractiveMarkerFeedbackConstPtr &feedback )
    {
        marker_current_raw_pose_.position = feedback -> pose.position;
        marker_current_raw_pose_.orientation = feedback -> pose.orientation;

        current_pose_.x = feedback -> pose.position.x;
        current_pose_.y = feedback -> pose.position.y;

        tf2::Quaternion q;
        tf2::fromMsg(feedback -> pose.orientation, q);
        tf2::Matrix3x3 mat(q);
        double roll, pitch, yaw;
        mat.getRPY( roll, pitch, yaw );

        current_pose_.theta = RAD2DEG(yaw);
    }

    void publishTransform()
    {
        // static tf::TransformBroadcaster br;
        // tf::Transform transform;
        // transform.setOrigin( tf::Vector3(vel_msg_.SpeedX, vel_msg_.SpeedY, 0.0) );
        // tf::Quaternion q;
        // q.setRPY(0, 0, vel_msg_.SpeedAngle);
        // transform.setRotation(q);
        // //marker_pub_.publish(box_marker_);
        // br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "world_link", "agv_link"));
        // br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "world_link", "elevator_link"));
    }
};