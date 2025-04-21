#include <ros/ros.h>
#include <actionlib/client/simple_action_client.h>
#include <actionlib/client/terminal_state.h>
#include <std_msgs/Int32.h>
#include <vector>
#include <iostream>
#include <numeric>
#include <functional>
// #include <camera_custom_panel_msgs/ExecuteNodeAction.h>

std::vector<int> total;
int result = 0;

void chatterCallback(const std_msgs::Int32::ConstPtr &msg, int cam)
{
    total[cam] = msg -> data;
    result = std::accumulate(total.begin(), total.end(), 0) / total.size();
    ROS_ERROR_STREAM(result);
}

int main(int argc, char **argv)
{
    ros::init(argc, argv, "test_subscribers");
    ros::NodeHandle nh;
    ROS_ERROR_STREAM("Iniciado");

    ros::Publisher chatter_pub1 = nh.advertise<std_msgs::Int32>("chatter1", 1000);
    ros::Publisher chatter_pub2 = nh.advertise<std_msgs::Int32>("chatter2", 1000);
    ros::Publisher chatter_pub3 = nh.advertise<std_msgs::Int32>("chatter3", 1000);

    std_msgs::Int32 msg;
    ros::Rate loop_rate(10);
    // ros::Subscriber sub1 = nh.subscribe("chatter1", 1000, chatterCallback);
    // ros::Subscriber sub2 = nh.subscribe("chatter2", 1000, chatterCallback);
    // ros::Subscriber sub3 = nh.subscribe("chatter3", 1000, chatterCallback);

    std::vector<ros::Subscriber> subscribers;

    for (int i = 0; i < 3; i++)
    {
        std::string name = "chatter" + std::to_string(i+1);
        ROS_ERROR_STREAM(name);
        // boost::function < void(const std_msgs::Int32::ConstPtr&);
        ros::Subscriber sub = nh.subscribe<std_msgs::Int32>(name, 1000, boost::bind(chatterCallback, _1, i));
        subscribers.push_back(sub);
        total.push_back(0);
    }
    msg.data = 3;
    while (ros::ok())
    {
        chatter_pub1.publish(msg);
        chatter_pub2.publish(msg);
        chatter_pub3.publish(msg);

        ros::spinOnce();

        loop_rate.sleep();
    }

    // actionlib::SimpleActionClient<camera_custom_panel_msgs::ExecuteNodeAction> ac("launcher_node", true);

    // ROS_INFO("Waiting for action server to start.");
    // // wait for the action server to start
    // ac.waitForServer(); // will wait for infinite time

    // ROS_INFO("Action server started, sending goal.");
    // // send a goal to the action
    // camera_custom_panel_msgs::ExecuteNodeGoal goal;
    // goal.button_name = "asd";
    // goal.enable = true;
    // ac.sendGoal(goal);

    // // wait for the action to return
    // bool finished_before_timeout = ac.waitForResult(ros::Duration(30.0));

    // if (finished_before_timeout)
    // {
    //     actionlib::SimpleClientGoalState state = ac.getState();
    //     ROS_INFO("Action finished: %s", state.toString().c_str());
    // }
    // else
    // {
    //     ROS_INFO("Action did not finish before the time out.");
    //     ac.cancelGoal();
    // }

    // ROS_ERROR_STREAM(ac.getResult());

    // exit
    ros::spin();
    return 0;
}