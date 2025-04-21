#include <ros/ros.h>
#include <tf/transform_broadcaster.h>
#include <actionlib/server/simple_action_server.h>
#include "../include/agv_connection/pr_udp_connector.h"
#include "../include/agv_connection/pr_udp_txStructure.h"

// including agvTX messages
#include <agv_msgs/AGVTX.h> //used for give recvfrom the structure that it will return
#include <agv_msgs/AGVUDPAction.h>
#include <agv_msgs/AGVSystemInfo.h>
#include <agv_msgs/AGVElevationControl.h>
#include <agv_msgs/AGVNodeControl.h>
#include <agv_msgs/AGVVelocityControl.h>
#include <agv_msgs/AGVConfig.h>
#include <nav_msgs/Path.h>
#include <geometry_msgs/PoseStamped.h>

#ifndef DEG2RAD
#define DEG2RAD(x) ((x) * 0.017453293)
#endif

class AGVTX
{
protected:
    ros::NodeHandle nh_;
    actionlib::SimpleActionServer<agv_msgs::AGVUDPAction> as_; // NodeHandle instance must be created before this line. Otherwise strange error occurs.
    std::string action_name_;
    // create messages that are used to published feedback/result
    agv_msgs::AGVUDPFeedback feedback_;
    agv_msgs::AGVUDPResult result_;
    rawTX rawData_;
    bool conexionActive_ = false;
    int NodeQuantity_ = 0;
    nav_msgs::Path path_;

    // if needed define the publisher and subscriber here
    ros::Publisher pub_path_;
    ros::Subscriber subconfig_;
    ros::Subscriber subelev_;
    ros::Subscriber subnodes_;
    ros::Subscriber subvel_;

public:
    AGVTX(std::string name) : as_(nh_, name, boost::bind(&AGVTX::executeCB, this, _1), false),
                              action_name_(name)
    {
        as_.start();

        // if needed define the publisher and subscriber here
        // susbcribers for each type of AGVRX msg
        subconfig_ = nh_.subscribe("tx/Config", 1000, &AGVTX::configCB, this);
        subelev_ = nh_.subscribe("tx/ElevationControl", 1000, &AGVTX::elevationControlCB, this);
        subnodes_ = nh_.subscribe("tx/NodeControl", 1000, &AGVTX::nodeControlCB, this);
        subvel_ = nh_.subscribe("tx/VelocityControl", 1000, &AGVTX::velocityControlCB, this);
        pub_path_ = nh_.advertise<nav_msgs::Path>("tx/Path", 1000, true);
        
        ROS_INFO("UDP TX server started");
    }

    ~AGVTX(void) {}

    // configControl topic subscriber callback
    void configCB(const agv_msgs::AGVConfig::ConstPtr &msg)
    {
        rawData_.ElevMax = msg->ElevMax;
        rawData_.ResetSafety = msg->ResetSafety;
        rawData_.EnableMovement = msg->EnableMovement;
        rawData_.EnableElevation = msg->EnableElevation;
        rawData_.Center_Order = msg->Center_Order;
        rawData_.EnableSound = msg->EnableSound;
        rawData_.SaveNodeConfirmation = msg->SaveNodeConfirmation;
        rawData_.NodeQuantity = msg->NodeQuantity;
        rawData_.VelocityControl = msg->VelocityControl;
        rawData_.EnableCharge = msg->EnableCharge;
        for (size_t i = 0; i < 4; i++)
        {
            rawData_.IP[i] = msg->IP[i];
        }
        conexionActive_ = msg->UDPConexionActive;
        NodeQuantity_ = msg->NodeQuantity;

        // ROS_INFO("NodeQ: %i", NodeQuantity_);
        // ROS_INFO("PathQ: %i", path_.poses.size());
        if (NodeQuantity_ > 0 && path_.poses.size() >= NodeQuantity_)
        {
            nav_msgs::Path path;
            for (size_t i = 0; i < NodeQuantity_; i++)
            {
                geometry_msgs::PoseStamped pose;
                pose = path_.poses[i];
                path.poses.push_back(pose);
            }
            path.header.stamp = ros::Time::now();
            path.header.frame_id = "world_link";
            pub_path_.publish(path);
        }
    }
    
    // elevationControl topic subscriber callback
    void elevationControlCB(const agv_msgs::AGVElevationControl::ConstPtr &msg)
    {
        rawData_.ElevUp = msg->ElevUp;
        rawData_.ElevDown = msg->ElevDown;
    }

    // nodeControl topic subscriber callback
    void nodeControlCB(const agv_msgs::AGVNodeControl::ConstPtr &msg)
    {
        rawData_.TargetStation = msg->TargetStation;
        rawData_.SafetyStatus = msg->SafetyStatus;
        rawData_.Speed = int(100 * (msg->Speed / 0.5));
        for (size_t i = 0; i < 20; i++)
        {
            rawData_.x[i] = 1000 * msg->x[i];
            rawData_.y[i] = 1000 * msg->y[i];
            rawData_.angle[i] = msg->angle[i];
        }

        nav_msgs::Path path;

        for (size_t i = 0; i < 20; i++)
        {
            geometry_msgs::PoseStamped pose;
            tf::Quaternion q;
            pose.header.stamp = ros::Time::now();
            pose.header.frame_id = "world_link";
            pose.pose.position.x = msg->x[i];
            pose.pose.position.y = msg->y[i];
            q.setRPY(0, 0, DEG2RAD(msg->angle[i]));
            pose.pose.orientation.x = q.x();
            pose.pose.orientation.y = q.y();
            pose.pose.orientation.z = q.z();
            pose.pose.orientation.w = q.w();

            path.header.stamp = ros::Time::now();
            path.header.frame_id = "world_link";
            path.poses.push_back(pose);
        }

        path_ = path;

        if (NodeQuantity_ > 0 && path_.poses.size() >= NodeQuantity_)
        {
            nav_msgs::Path pathP;
            for (size_t i = 0; i < NodeQuantity_; i++)
            {
                geometry_msgs::PoseStamped pose;
                pose = path_.poses[i];
                pathP.poses.push_back(pose);
            }
            pathP.header.stamp = ros::Time::now();
            pathP.header.frame_id = "world_link";
            pub_path_.publish(pathP);
        }
    }

    // velocityControl topic subscriber callback
    void velocityControlCB(const agv_msgs::AGVVelocityControl::ConstPtr &msg)
    {
        rawData_.SpeedX = 1000 * msg->SpeedX;
        rawData_.SpeedY = 1000 * msg->SpeedY;
        rawData_.SpeedAngle = 1000 * msg->SpeedAngle;
    }

    void executeCB(const agv_msgs::AGVUDPGoalConstPtr &goal) // add GoalConstPtr after action file name
    {
        // this block is needed to handle cancelation during processing
        bool success = true;                        // init sucess of action
        if (as_.isPreemptRequested() || !ros::ok()) // handle action cancel
        {
            ROS_INFO("%s: Preempted", action_name_.c_str());
            // set the action state to preempted
            as_.setPreempted();
            success = false;
        }

        AGVDriver agvdriver(goal->ip, goal->port);
        ros::Rate loop_rate(goal->rate);
        uint8_t watchdog_counter = 0;

        std::cout << ":: Nodo de escritura iniciado     ::" << std::endl;
        std::cout << ":: Esperando dirección de lectura ::" << std::endl;

        while (ros::ok() && !conexionActive_)
        {
            ros::Duration(0.1).sleep();
        }
        std::cout << ":: " << int(rawData_.IP[0]) << "." << int(rawData_.IP[1]) << "." << int(rawData_.IP[2]) << "." << int(rawData_.IP[3])
                  << "<->" << goal->ip << " ::" << std::endl;
        std::cout << ":: Enviando datos!                ::" << std::endl;

        while (ros::ok() && conexionActive_ == true)
        {
            ros::Time stamp = ros::Time::now();
            // Serializing the msg for send it
            // char buffer[sizeof(rawData)];
            // memcpy(buffer, &rawData, sizeof(rawData));

            // incrementa watchdog
            ++watchdog_counter;

            rawData_.Watchdog1 = watchdog_counter;
            rawData_.Watchdog2 = watchdog_counter;

            // std::cout << "IP = " << rawData_.IP[3] << std::endl;

            // Sends the data
            ssize_t bytes_sent = sendto(agvdriver.sockfd, &rawData_, sizeof(rawData_), 0,
                                (struct sockaddr *)&agvdriver.address, sizeof(agvdriver.address));

            if (bytes_sent < 0)
            {
                perror("Error al enviar datos");
            }

            ros::spinOnce();
            loop_rate.sleep();

            ros::Duration stampreceive = ros::Time::now() - stamp - loop_rate.cycleTime();
        }

        if (success) // set sucess
        {
            ROS_INFO("%s: Succeeded", action_name_.c_str());
            // set the action state to succeeded
            as_.setSucceeded(result_);
        }
    }
};

int main(int argc, char **argv)
{
    ros::init(argc, argv, "UDPtx");

    AGVTX name("UDPtx");

    ros::spin();

    return 0;
}