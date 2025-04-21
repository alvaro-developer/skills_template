#include <ros/ros.h>
#include <geometry_msgs/Pose2D.h>
#include <geometry_msgs/Pose.h>
#include <control_msgs/JointControllerState.h>
#include <agv_msgs/AGVVelocityControl.h>
#include <agv_msgs/AGVInfo.h>
#include <agv_msgs/AGVMarkerPoseArray.h>
#include <agv_msgs/AGVLaser.h>
#include <std_msgs/Float64.h>
#include <std_msgs/Float32.h>
#include <agv_msgs/AGVConfig.h>
#include <cmath>
#include <interactive_markers/interactive_marker_server.h>
#include <visualization_msgs/InteractiveMarker.h>
#include <visualization_msgs/Marker.h>
#include <tf/tf.h>
#include <eigen_conversions/eigen_msg.h>
#include <tf/transform_broadcaster.h>
#include <std_msgs/Bool.h>
#include <std_msgs/Int32.h>
#include <sensor_msgs/JointState.h>

#ifndef RAD2DEG
#define RAD2DEG(x) ((x) / 0.017453293)
#endif
#ifndef DEG2RAD
#define DEG2RAD(x) ((x) * 0.017453293)
#endif

#pragma once

class agv_controller_input
{
protected:
    /*
        Messages for storage and publish the robot velocities
    */
    agv_msgs::AGVVelocityControl vel_msg_, relative_vel_msg_;
    std_msgs::Float64 xpose_, ypose_, rot_, current_x, current_y, current_theta;
    float realrot_, vel_limit_, vel_angle_limit_, mult_ = 1, relative_angle_vel_;
    bool centeredStop_ = false, centerOrder_ = false, autoMode_ = false,cancel_trajectory = false, isfake_ = false,fake_controller, first_pose_ = true, brake_object_detected_ = false, stop_object_detected_ = false, simulation_start_ = false;
    ros::Subscriber agv_config_sub_,cancel_traj_,vellimit_, sub_pose_, sub_rviz_pose_, sub_info_, sub_xcommand_, sub_ycommand_, sub_rotcommand_, sub_laser_, sim_signal_;
    ros::Publisher xcommand_, ycommand_, rot_command_, vel_pub_, saved_pose_pub_, joint_state_raw_pub_;
    visualization_msgs::Marker box_marker_;
    geometry_msgs::Pose2D current_pose_;
    //agv_msgs::AGVMarkerPose pose_input_;
    sensor_msgs::JointState joint_state_raw_;
    int detection_lvl_ = 0;

public:

    agv_controller_input(){};

    /*
        Class initializer, it checks if the controller is fake (simulation) or real.
        If is fake or real, it has a initializer for each one.
    */
    agv_controller_input(ros::NodeHandle nh_)
    {        
        //subscribers for take the input pose and the real pose
        sub_pose_ = nh_.subscribe("agv_pose", 1000, &agv_controller_input::agvPoseTargetCallback, this);
        cancel_traj_ = nh_.subscribe("cancel_trajectory", 1000, &agv_controller_input::cancelTrajCB, this);

        vel_limit_ = 0.3;
        vel_angle_limit_ = 0.3;
    
        nh_.getParam("agv_controller_input/fake_controller",fake_controller);
        if(fake_controller)
        {
            //function for init all needed for use the class if is a simulation
            isfake_ = true;
            fake_agv_controller_input_base_init(nh_);
            ROS_INFO_STREAM("INICIALIZANDO LAS BASES FALSAS");
        }else
        {
            //function for init all needed for use the class
            ROS_INFO_STREAM("INICIALIZANDO LAS BASES BASE");
            isfake_ = false;
            agv_controller_input_base_init(nh_);  
        } 
    }

    /*
        Function that sets up a new agv_rviz_poses publisher for init the class for the marker subclass and publish 
    */
    void agv_controller_input_marker(ros::NodeHandle nh_)
    {
        saved_pose_pub_ = nh_.advertise<agv_msgs::AGVMarkerPoseArray>("agv_rviz_poses", 1000, true);
    } 

    /*
        Function used for initialize the class when the controller is for a real AGV.
        It sets:
            - A subscriber to the real robot information for get the robot pose.
            - Joint commands publishers for give each controll the pose where the AGV has to go.
            - Joint state subcribers for get the controller output.
            - A publisher for give the AGV the controller output.
            - A publisher for agv_rviz_poses for the button panel.
            - A publisher for joint_state_raw. The controller reads it for get the joints, fake or not, for update their state in the controller.
        For Security it publish a velocity of 0.
    */
    void agv_controller_input_base_init(ros::NodeHandle nh_)
    {
        vel_msg_.SpeedX = 0;
        vel_msg_.SpeedY = 0;
        vel_msg_.SpeedAngle = 0;
        
        agv_config_sub_ = nh_.subscribe("tx/Config", 1000, &agv_controller_input::agvConfigCallback, this);

        //subscriber for read the real position of the agv
        sub_info_ = nh_.subscribe("rx/Info", 1000, &agv_controller_input::agvRealPoseCallback, this);
        sub_laser_ = nh_.subscribe("rx/Laser", 1000, &agv_controller_input::agvLaserCallback, this);
        vellimit_ = nh_.subscribe("velocity_limit", 1000, &agv_controller_input::agvvelLimitCallback, this);

        //publisher for the robot commands and velocity
        xcommand_ = nh_.advertise<std_msgs::Float64>("xaxis_joint/command", 1000, true);
        ycommand_ = nh_.advertise<std_msgs::Float64>("yaxis_joint/command", 1000, true);
        rot_command_ = nh_.advertise<std_msgs::Float64>("rotaxis_joint/command", 1000, true);

        // Publishing the velocity 0 command
        vel_pub_ = nh_.advertise<agv_msgs::AGVVelocityControl>("tx/VelocityControl", 1000, true);
        vel_pub_.publish(vel_msg_);

        saved_pose_pub_ = nh_.advertise<agv_msgs::AGVMarkerPoseArray>("agv_rviz_poses", 1000, true);
        joint_state_raw_pub_ = nh_.advertise<sensor_msgs::JointState>("joint_state_raw", 1000, true);

        // subscribers for read the generated command from the controller
        sub_xcommand_ = nh_.subscribe("xaxis_joint/state", 1000, &agv_controller_input::xstateCallback, this);
        sub_ycommand_ = nh_.subscribe("yaxis_joint/state", 1000, &agv_controller_input::ystateCallback, this);
        sub_rotcommand_ = nh_.subscribe("rotaxis_joint/state", 1000, &agv_controller_input::rotstateCallback, this);
    } 

    /*
        Function used for initialize the class when the controller is for a representation in rviz for an AGV.
        it sets:
            - Joint commands publishers for give each controll the pose where the AGV representation has to go.
            - Joint state subcribers for get the fake controller output.
            - A publisher for joint_state_raw. The controller reads it for get the joints, fake or not, for update their state in the controller.
    */
    void fake_agv_controller_input_base_init(ros::NodeHandle nh_)
    {
        vel_msg_.SpeedX = 0;
        vel_msg_.SpeedY = 0;
        vel_msg_.SpeedAngle = 0;

        // current_pose_.x = 0;
        // current_pose_.y = 0;
        // current_pose_.theta = 0;

        //subscriber for take the simulated agv to the real agv pose
        sim_signal_ = nh_.subscribe("/agv/start_simulating", 1000, &agv_controller_input::simSignalCB, this);
        //subscriber for read the real position of the agv
        sub_info_ = nh_.subscribe("rx/Info", 1000, &agv_controller_input::agvRealPoseCallback, this);

        //publisher for the robot commands and velocity
        xcommand_ = nh_.advertise<std_msgs::Float64>("fake_xaxis_joint/command", 1000, true);
        ycommand_ = nh_.advertise<std_msgs::Float64>("fake_yaxis_joint/command", 1000, true);
        rot_command_ = nh_.advertise<std_msgs::Float64>("fake_rotaxis_joint/command", 1000, true);
        joint_state_raw_pub_ = nh_.advertise<sensor_msgs::JointState>("joint_state_raw", 1000, true);
        
        // subscribers for read the generated command from the controller
        sub_xcommand_ = nh_.subscribe("fake_xaxis_joint/state", 1000, &agv_controller_input::xstateCallback, this);
        sub_ycommand_ = nh_.subscribe("fake_yaxis_joint/state", 1000, &agv_controller_input::ystateCallback, this);
        sub_rotcommand_ = nh_.subscribe("fake_rotaxis_joint/state", 1000, &agv_controller_input::rotstateCallback, this);
        //sub_spbutton_ = nh_.subscribe("save_pose_button", 1000, &agv_controller_input::spbuttonCallback, this);
    }

    /*
        @brief Callbacks for take the output command from the controller.
    */
    void xstateCallback(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        //vel_msg_.SpeedX = valueSaturation(msg -> command, vel_limit_ * mult_);
        vel_msg_.SpeedX = msg -> command;
    }

    void ystateCallback(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        //vel_msg_.SpeedY = valueSaturation(msg -> command, vel_limit_  * mult_);
        vel_msg_.SpeedY = msg -> command;
    }

    void rotstateCallback(const control_msgs::JointControllerState::ConstPtr &msg)
    {
        relative_vel_msg_.SpeedAngle = valueSaturation(msg -> command, vel_angle_limit_ * mult_);
        vel_msg_.SpeedAngle = relative_vel_msg_.SpeedAngle;
    }

    /*
        @brief Callback for listen the start_simulating topic and start simulating.
    */
    void simSignalCB(const std_msgs::Bool::ConstPtr &msg)
    {
        simulation_start_ = true;
    }

    /*
        @brief Function that saturates a value.
        @param float Value to saturate.
        @param float Saturation limit. 
    */
    float valueSaturation(double value, float saturation_limit)
    {
        if (!saturation_limit)
            return 0;

        double result = value;
        if (value >= saturation_limit || value < -saturation_limit)
        {
            int signo = (value >= 0) - (value < 0);
            result = signo * saturation_limit;
        } 
        return result;
    }

    /*
        @brief Function for calculate the compose velocity and for fix the angular real vel.
        @param agv_msgs::AGVVelocityControl Smart pointer for return the calculated velocity.
    */
    void saturateAbsVel(agv_msgs::AGVVelocityControl &fixed_vel)
    {
        float vel_abs = sqrt(pow(vel_msg_.SpeedX, 2) + pow(vel_msg_.SpeedY, 2));

        if (!(mult_ * vel_limit_))
        { 
            fixed_vel.SpeedX = 0;
            fixed_vel.SpeedY = 0;
            return;
        }

        if (vel_abs >= mult_ * vel_limit_)
        {
            fixed_vel.SpeedX = (mult_ * vel_limit_ / vel_abs) * vel_msg_.SpeedX;
            fixed_vel.SpeedY = (mult_ * vel_limit_ / vel_abs) * vel_msg_.SpeedY;
        } else
        {
            fixed_vel.SpeedX = vel_msg_.SpeedX;
            fixed_vel.SpeedY = vel_msg_.SpeedY;
        } 
        //ROS_INFO_STREAM("Compose_vel " << compose_vel << " fixed_vel.x " << fixed_vel.SpeedX << " fixed_vel.y " << fixed_vel.SpeedY);
    }

    /*
        @brief Callback for get the real agv pose. 
    */
    void agvRealPoseCallback(const agv_msgs::AGVInfo::ConstPtr &msg)
    {
        centeredStop_ = msg -> CenteredStop;
        autoMode_ = msg -> AutoMode;
        if(!fake_controller)
        {
            if(first_pose_)
            {
                xpose_.data = msg -> PosX;
                ypose_.data = msg -> PosY;
                rot_.data = DEG2RAD(msg -> Rot);

                xcommand_.publish(xpose_);
                ycommand_.publish(ypose_);
                rot_command_.publish(rot_);
                first_pose_ = false;
            } 

            if(!autoMode_ || centerOrder_)
            {
                xpose_.data = msg -> PosX;
                ypose_.data = msg -> PosY;
                rot_.data = DEG2RAD(msg -> Rot);

                xcommand_.publish(xpose_);
                ycommand_.publish(ypose_);
                rot_command_.publish(rot_);
            } 

            current_pose_.theta = msg -> Rot;
            realrot_ = msg -> Rot;
        } 
        if((fake_controller && first_pose_) || simulation_start_)
        {
            current_pose_.x = msg -> PosX;
            current_pose_.y = msg -> PosY;
            current_pose_.theta = DEG2RAD(msg -> Rot);

            xpose_.data = msg -> PosX;
            ypose_.data = msg -> PosY;
            rot_.data = DEG2RAD(msg -> Rot);

            xcommand_.publish(xpose_);
            ycommand_.publish(ypose_);
            rot_command_.publish(rot_);
            simulation_start_ = false;
            first_pose_ = false;
        }
    }

    /*
        @brief Callback for get the information of the laser topic.
        If it's detecting something on his brake zone, it will set mult_ variable to 0.2.
        mult_ variable works as multiplier for reduce the velocity or stop the agv.
    */
    void agvLaserCallback(const agv_msgs::AGVLaser::ConstPtr &msg)
    {
        if (!msg -> StopZoneBackLaserDetection && !msg -> StopZoneFrontLaserDetection && 
            !msg -> BrakeZoneBackLaserDetection && !msg -> BrakeZoneFrontLaserDetection)
        {
                detection_lvl_ = 0;
        } 

        if (msg -> BrakeZoneBackLaserDetection || msg -> BrakeZoneFrontLaserDetection)
        {
            if(msg -> BrakeZoneBackLaserDetection && (relative_vel_msg_.SpeedX < 0 || relative_vel_msg_.SpeedY < 0))
            {
                detection_lvl_ = 1;
               
            }

            if(msg -> BrakeZoneFrontLaserDetection && (relative_vel_msg_.SpeedX > 0 || relative_vel_msg_.SpeedY > 0))
            {
                detection_lvl_ = 1;
                
            }
        } 
        if (msg -> StopZoneBackLaserDetection || msg -> StopZoneFrontLaserDetection)
        {
            if(msg -> StopZoneBackLaserDetection && (relative_vel_msg_.SpeedX < 0 || relative_vel_msg_.SpeedY < 0))
            {
                detection_lvl_ = 2;
                
            }

            if(msg -> StopZoneFrontLaserDetection && (relative_vel_msg_.SpeedX > 0 || relative_vel_msg_.SpeedY > 0))
            {
                detection_lvl_ = 2;
            }
        }

        switch (detection_lvl_)
        {
        case 0:
            mult_ = 1;
            //ROS_WARN_STREAM("Todo bien");
            break;
        case 1:
            mult_ = 0.2;
            //ROS_WARN_STREAM("Safety distance reduction speed");
            break;
        case 2:
            mult_ = 0;
            //ROS_WARN_STREAM("Safety distance stop");
            break;
        }

    }

    void agvvelLimitCallback(const std_msgs::Float32::ConstPtr &msg)
    {
        vel_limit_ = msg -> data;
    } 


    void agvConfigCallback(const agv_msgs::AGVConfig::ConstPtr &msg)
    {
        centerOrder_ = msg -> Center_Order;
    } 

    /* 
        @brief Function that takes the genereted velocities by the controllers and the real robot rotation 
        for transform it to a relative velocity.
    */
    void velAbs2velRel()
    { 
        //publish all the data as the final step
        if(isfake_ == false)
        {
            // if(autoMode_ && !centerOrder_)
            // {
                if(mult_)
                {
                    agv_msgs::AGVVelocityControl fixed_vel;
                    fixed_vel.SpeedX = 0;
                    fixed_vel.SpeedY = 0;
                    saturateAbsVel(fixed_vel);

                    relative_vel_msg_.SpeedX = (fixed_vel.SpeedX * cos(DEG2RAD(realrot_)) + fixed_vel.SpeedY * sin(DEG2RAD(realrot_)));
                    relative_vel_msg_.SpeedY = -1 * (fixed_vel.SpeedX * sin(DEG2RAD(realrot_)) - fixed_vel.SpeedY * cos(DEG2RAD(realrot_)));
                    relative_vel_msg_.SpeedAngle = relative_vel_msg_.SpeedAngle * 0.0625;
                }
                else
                {
                    relative_vel_msg_.SpeedX = 0;
                    relative_vel_msg_.SpeedY = 0;
                    relative_vel_msg_.SpeedAngle = 0;
                }
            // }
            // else if(!autoMode_ || centerOrder_)
            // {
            //     xpose_.data = current_pose_.x;
            //     ypose_.data = current_pose_.y;
            //     rot_.data = current_pose_.theta;
            //     // relative_vel_msg_.SpeedX = 0;
            //     // relative_vel_msg_.SpeedY = 0;
            //     // relative_vel_msg_.SpeedAngle = 0;              
            // } 
            
            // if(centeredStop_)
            // {
            //     relative_vel_msg_.SpeedX = 0;
            //     relative_vel_msg_.SpeedY = 0;
            //     relative_vel_msg_.SpeedAngle = 0;

            //     // xpose_.data = current_pose_.x;
            //     // ypose_.data = current_pose_.y;
            //     // rot_.data = current_pose_.theta;
            //     // xcommand_.publish(current_x);
            //     // ycommand_.publish(current_y);
            //     // rot_command_.publish(current_theta);
            // } 
            
            vel_pub_.publish(relative_vel_msg_);
        }      
        
        xcommand_.publish(xpose_);
        ycommand_.publish(ypose_);
        rot_command_.publish(rot_);
    }
    
    /*
        @brief Callback for take the real AGV position. 
    */
    void agvPoseTargetCallback(const geometry_msgs::Pose2D::ConstPtr &msg)
    {
        xpose_.data = msg->x;
        ypose_.data = msg->y;
        rot_.data = DEG2RAD(msg->theta);
    }
    
    void cancelTrajCB(const std_msgs::Bool::ConstPtr &msg)
    {
        cancel_trajectory = msg -> data;
    } 

    /*
        @brief If the node is for a simulated AGV it publish it's tranform, calculating it.
        @param ros::Duration rate of time for calculate the pose.
    */
    void publishTransform(ros::Duration rate)
    {
        static tf::TransformBroadcaster br;
        tf::Transform transform;
        
        // fixed_vel is used for storage the velocities after calculate Thales Theorem
        agv_msgs::AGVVelocityControl fixed_vel;
        fixed_vel.SpeedX = 0;
        fixed_vel.SpeedY = 0;
        saturateAbsVel(fixed_vel);

        // calculating current pose 
        current_pose_.x += fixed_vel.SpeedX * rate.toSec();// * 5;
        current_pose_.y += fixed_vel.SpeedY * rate.toSec();// * 5;
        current_pose_.theta += vel_msg_.SpeedAngle * rate.toSec();// * 40;
        // ROS_INFO_STREAM("current_pose_.theta" << current_pose_.theta);

        if(current_pose_.theta > M_PI)
        {
            current_pose_.theta += - 2 * M_PI;
        }
        else if (current_pose_.theta < (-1 * M_PI))
        {
           current_pose_.theta += 2 * M_PI; 
        }
        // ROS_INFO_STREAM("after calculate pi" << current_pose_.theta);      
        // ROS_INFO_STREAM("after calculate pi rad" << RAD2DEG(current_pose_.theta)); 

        
        joint_state_raw_.position = { current_pose_.x, current_pose_.y, RAD2DEG(current_pose_.theta) }; 
        joint_state_raw_.velocity = { fixed_vel.SpeedX, fixed_vel.SpeedY, RAD2DEG(vel_msg_.SpeedAngle) }; 
        joint_state_raw_pub_.publish(joint_state_raw_);
        
        

        transform.setOrigin( tf::Vector3(current_pose_.x, current_pose_.y, 0.0));
        tf::Quaternion q;
        q.setRPY(0, 0, current_pose_.theta);
        transform.setRotation(q);
        // ROS_INFO_STREAM("LAST QUATERNION: W" << q.getW() << " Z: " << q.getZ());
    
        //marker_pub_.publish(box_marker_);
        br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "world_link", "fake_agv_link"));
        br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "world_link", "fake_elevator_link"));
    }

};
