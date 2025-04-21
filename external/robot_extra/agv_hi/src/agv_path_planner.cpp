#include <ros/ros.h>
#include <agv_msgs/AGVMarkerPoseArray.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2_ros/transform_broadcaster.h>
#include <tf2_ros/transform_listener.h>
#include <geometry_msgs/TransformStamped.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Float64.h>
#include <tf2/convert.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.h>
#include <control_msgs/JointControllerState.h>
#include <std_msgs/String.h>

#ifndef RAD2DEG
#define RAD2DEG(x) ((x) / 0.017453293)
#endif
#ifndef DEG2RAD
#define DEG2RAD(x) ((x) * 0.017453293)
#endif

bool skip_marker_ = false;

class AgvPathPlanner
{
  public:
    /*
        @brief Init the AgvPathPlanner with the publishers and subscribers needed.
        It also init a tf buffer for publish the simulation transform latter.
        @param NodeHandle NodeHandle for init the publishers and subscribers  
    */
    AgvPathPlanner(ros::NodeHandle nh)
    {
        marker_pose_ = nh.subscribe("agv_rviz_poses", 1000, &AgvPathPlanner::markerArrayCB, this);
        sim_signal_ = nh.subscribe("start_simulating", 1000, &AgvPathPlanner::simSignalCB, this);
        movement_signal_ = nh.subscribe("execute_agv", 1000, &AgvPathPlanner::movSignalCB, this);
        cancel_trajectory_sub_ = nh.subscribe("cancel_trajectory", 1000, &AgvPathPlanner::cancelTrajCB, this);

        xaxis_sub_ = nh.subscribe("xaxis_joint/state", 1000, &AgvPathPlanner::xaxisCB, this);
        yaxis_sub_ = nh.subscribe("yaxis_joint/state", 1000, &AgvPathPlanner::yaxisCB, this);
        rotaxis_sub_ = nh.subscribe("rotaxis_joint/state", 1000, &AgvPathPlanner::rotaxisCB, this);

        fake_xaxis_sub_ = nh.subscribe("fake_xaxis_joint/state", 1000, &AgvPathPlanner::fakexaxisCB, this);
        fake_yaxis_sub_ = nh.subscribe("fake_yaxis_joint/state", 1000, &AgvPathPlanner::fakeyaxisCB, this);
        fake_rotaxis_sub_ = nh.subscribe("fake_rotaxis_joint/state", 1000, &AgvPathPlanner::fakerotaxisCB, this);
        stop_trajectory_sub = nh.subscribe("stop_trajectory", 1000, &AgvPathPlanner::stopTrajCB, this);

        pose_pub_ = nh.advertise<geometry_msgs::Pose2D>("agv/agv_pose", 1000, this);
        fake_pose_pub_ = nh.advertise<geometry_msgs::Pose2D>("fake_agv/agv_pose", 1000, this);
        tfBuffer.isUsingDedicatedThread();
    }

    /*
        @brief Callback for take the poses from agv_rviz_poses.
    */
    void markerArrayCB(const agv_msgs::AGVMarkerPoseArray::ConstPtr &msg)
    {
        marker_array_.poses = msg -> poses;
    }

    /*
        @brief Callback for listen the start_simulating topic and start simulating.
    */
    void simSignalCB(const std_msgs::Bool::ConstPtr &msg)
    {
        stop_trajectory_ = false;
        moveRobotWithMarker(true);
    }

    /*
        @brief Callback for listen the execute_agv topic and start moving the agv calling moveRobotWithMarker.
    */
    void movSignalCB(const std_msgs::Bool::ConstPtr &msg)
    {
        stop_trajectory_ = false;
        moveRobotWithMarker(false);
    }

    void cancelTrajCB(const std_msgs::Bool::ConstPtr &msg)
    {
        cancel_trajectory_ = msg -> data;
    }

    void xaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        current_x_ = msg -> process_value;
    }
    void yaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        current_y_ = msg -> process_value;
    }
    void rotaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        current_rot_ = msg -> process_value;
    }
    
    void fakexaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        fake_current_x_ = msg -> process_value;
    }
    void fakeyaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        fake_current_y_ = msg -> process_value;
    }
    void fakerotaxisCB(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        fake_current_rot_ = msg -> process_value;
    }

    void stopTrajCB(const std_msgs::Bool::ConstPtr &msg)
    {
        stop_trajectory_ = msg -> data;
    }

    /*
        @brief Function that calculates the angle or a transformation in Z.
        @param TransformStamped Transform for calculate angle.
        @return From the quaternion of the Transform, the angle shortest path (rad).
    */
    float Tf2angle(geometry_msgs::TransformStamped transformStamped)
    {
        tf2::Quaternion q;
        tf2::fromMsg(transformStamped.transform.rotation, q);
        
        return q.getAngleShortestPath();
    }

    /*
        @brief Function that calculates the lenth of a transformation.
        @param TransformStamped Transform for calculate the distance.
        @return Square root from x² + y²
    */
    float Tf2distance(geometry_msgs::TransformStamped transform)
    {
       return sqrt(pow(transform.transform.translation.x , 2) + pow(transform.transform.translation.y , 2));
    }
     
    /*
        @brief Function that receives a bool for know if a simulation movement is called.
        @param sim If it's a simulation it will command the fake joint from the AGV robot.
        If it's not it will command the real joint.
    */
    void moveRobotWithMarker(bool sim)
    {
        ROS_INFO_STREAM("Planner started");
        std::string isfake = sim ? "fake_" : "";
        static tf2_ros::TransformBroadcaster br;
        float carrot_distance = 0.5, agv_target_distance = 0.15;
        geometry_msgs::Pose2D carrot_pose;

        float threshold;
        tf2_ros::TransformListener tfListener(tfBuffer);
        ros::Duration(1.0).sleep();
        
        int cnt = 1;

        for(geometry_msgs::Pose2D pose : marker_array_.poses)
        {
            geometry_msgs::TransformStamped transformStamped, transform_distance, target_distance, agv_current_transform, transformcarrot;
                       
            transformStamped.child_frame_id = "target_marker";
            transformStamped.header.frame_id = "world_link";
            transformStamped.transform.translation.x = pose.x;
            transformStamped.transform.translation.y = pose.y;
            transformStamped.transform.translation.z = 0;

            tf2::Quaternion q;
            q.setRPY( 0, 0, DEG2RAD(pose.theta));
            q = q.normalize();
            transformStamped.transform.rotation.x = q.getX();
            transformStamped.transform.rotation.y = q.getY();
            transformStamped.transform.rotation.z = q.getZ();
            transformStamped.transform.rotation.w = q.getW();
               
            do
            {   
                transformStamped.header.stamp = ros::Time::now();
                br.sendTransform(transformStamped);
                
                try
                {
                    transform_distance = tfBuffer.lookupTransform("target_marker", isfake + "agv_link", transformStamped.header.stamp,ros::Duration(3.0));                    
                }
                catch (tf2::TransformException &ex)
                {
                    //ROS_WARN("%s",ex.what());
                    //ros::Duration(1.0).sleep();
                    continue;
                }

                try
                {
                    agv_current_transform = tfBuffer.lookupTransform( "world_link", isfake + "agv_link", ros::Time::now(), ros::Duration(3.0));  
                }
                catch (tf2::TransformException &ex)
                {
                    // ROS_WARN("%s",ex.what());
                    // ros::Duration(1.0).sleep();
                    continue;
                }
                
                // ROS_WARN_STREAM("Distance: " << Tf2distance(transform_distance) << " carrot_pose.x: " << carrot_pose.x 
                //  << " pose.x: " << pose.x << " agv_current_transform.x: " << agv_current_transform.transform.translation.x);
                
                if(Tf2distance(transform_distance) > carrot_distance)
                {
                    double destination_ang = atan2(pose.x - agv_current_transform.transform.translation.x, pose.y - agv_current_transform.transform.translation.y);
                   
                    carrot_pose.x = agv_current_transform.transform.translation.x + 
                    (carrot_distance * sin(destination_ang));

                    carrot_pose.y = agv_current_transform.transform.translation.y + 
                    (carrot_distance * cos(destination_ang));

                    carrot_pose.theta = pose.theta;

                    // transformcarrot.header.stamp = ros::Time::now();
                    // transformcarrot.child_frame_id = "carrot";
                    // transformcarrot.header.frame_id = "world_link";
                    // transformcarrot.transform.translation.x = carrot_pose.x;
                    // transformcarrot.transform.translation.y = carrot_pose.y;
                    // transformcarrot.transform.translation.z = 0;
                    // tf2::Quaternion q;
                    // q.setRPY( 0, 0, DEG2RAD(pose.theta));
                    // q = q.normalize();
                    // transformcarrot.transform.rotation.x = q.getX();
                    // transformcarrot.transform.rotation.y = q.getY();
                    // transformcarrot.transform.rotation.z = q.getZ();
                    // transformcarrot.transform.rotation.w = q.getW();
                    // br.sendTransform(transformcarrot);

                }else
                {
                    // ROS_INFO_STREAM(carrot_pose);
                    carrot_pose = pose;
                    // ROS_INFO_STREAM(carrot_pose);
                }

                if(sim)
                {
                    fake_pose_pub_.publish(carrot_pose);
                }   
                else
                {
                    pose_pub_.publish(carrot_pose);
                } 

                bool current_published = false;
                while(stop_trajectory_)
                {
                    // while para la pausa
                    // mandar la posicion actual como target para que no se mueva
                    ROS_WARN_STREAM("STTOPED");

                    if(!current_published)
                    { 
                        current_published = true;
                        if(sim)
                        {   
                            carrot_pose.x = fake_current_x_;
                            carrot_pose.y = fake_current_y_;
                            carrot_pose.theta = RAD2DEG(fake_current_rot_);
                            fake_pose_pub_.publish(carrot_pose);
                        } 
                        else
                        {
                            // carrot_pose.x = current_x_;
                            // carrot_pose.y = current_y_;
                            carrot_pose.theta = RAD2DEG(current_rot_);
                            pose_pub_.publish(carrot_pose);
                        }
                    } 
                    ros::Duration(0.1).sleep();      
                } 

                if(skip_marker_ || cancel_trajectory_)
                {
                    skip_marker_ = false;
                    break;
                } 
                
                // ros::Duration(0.1).sleep(); // sleep for tenth a second
                // ros::spinOnce();
                
            }while (Tf2distance(transform_distance) > agv_target_distance || Tf2angle(transform_distance) > 0.5);
            ROS_WARN_STREAM("MARKER " << cnt << " REACHED");
            cnt++;
            if(cancel_trajectory_)
            {
                ROS_WARN_STREAM("Trajectory canceled carrot: " << carrot_pose.theta
                << " current: " << current_rot_);
                cancel_trajectory_ = false;
                carrot_pose.theta = RAD2DEG(current_rot_);

                if(sim)
                {   
                    carrot_pose.theta = RAD2DEG(fake_current_rot_);
                    fake_pose_pub_.publish(carrot_pose);
                } 
                else
                {
                    carrot_pose.x = current_x_;
                    carrot_pose.y = current_y_;
                    carrot_pose.theta = RAD2DEG(current_rot_);
                    pose_pub_.publish(carrot_pose);
                }
                break;
            } 
        } 
    }

  private:
    ros::Subscriber xaxis_sub_,yaxis_sub_,fake_xaxis_sub_,fake_yaxis_sub_,stop_trajectory_sub,fake_rotaxis_sub_,rotaxis_sub_,cancel_trajectory_sub_,marker_pose_, sim_signal_, movement_signal_;
    ros::Publisher pose_pub_, fake_pose_pub_;
    agv_msgs::AGVMarkerPoseArray marker_array_;
    std_msgs::Float64 xpose_, ypose_, rot_;
    tf2_ros::Buffer tfBuffer;
    bool cancel_trajectory_ = false, stop_trajectory_ = false;
    double current_x_,current_y_,current_rot_,fake_current_x_,fake_current_y_,fake_current_rot_;
    
};

void skipMarkerCB(const std_msgs::Bool::ConstPtr &msg)
{
    ROS_INFO_STREAM("Skipping marker");
    //skip_marker_ = msg -> data ? true : false;
    skip_marker_ = true;
} 

int main(int argc, char** argv)
{
    ros::init(argc, argv, "agv_rviz_controller");
    ros::NodeHandle nh;
    
    ros::Subscriber cancel_marker_ = nh.subscribe("skip_marker", 1000, skipMarkerCB);

    // create an interactive marker for our server
    ros::Rate loop_rate(10);

    AgvPathPlanner pathplanner(nh);

    ros::MultiThreadedSpinner spinner(0);
    spinner.spin();

    return 0;
}