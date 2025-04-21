/*
    Node used for 
*/
#include <ros/ros.h>
#include "../include/agv_connection/pr_udp_connector.h"
#include "../include/agv_connection/pr_udp_txStructure.h"
#include <signal.h>

rawTX rawData_;

// void securityOnClose(int sig)
// {
//     ROS_ERROR_STREAM("CLOSING CONNECTION");
//     // rawData_.ElevMax = 0;
//     // rawData_.EnableMovement = false;
//     // rawData_.EnableElevation = false;
//     // rawData_.VelocityControl = false;
//     // rawData_.EnableCharge = true;
//     // rawData_.IP[0] = uint8_t(192); 
//     // rawData_.IP[1] = uint8_t(168);
//     // rawData_.IP[2] = uint8_t(51);
//     // rawData_.IP[3] = uint8_t(245);
//     // //conexionActive_ = true;

//     // AGVDriver agvdriver("192.168.51.56", 7601);
//     // ros::Duration(1).sleep();
//     // ssize_t bytes_sent = sendto(agvdriver.sockfd, &rawData_, sizeof(rawData_), 0,
//     //                         (struct sockaddr *)&agvdriver.address, sizeof(agvdriver.address));
//     // ros::Duration(1).sleep();
//     // if (bytes_sent < 0)
//     // {
//     //     perror("Error al enviar datos");
//     // }
//     // ros::Duration(10).sleep();
    

//     ros::shutdown();
// }

int main(int argc, char **argv)
{
    ros::init(argc, argv, "UDPOnShutdown");
    
    //signal(SIGINT, securityOnClose);

    rawData_.ElevMax = 0;
    rawData_.EnableMovement = false;
    rawData_.EnableElevation = false;
    rawData_.VelocityControl = false;
    rawData_.SpeedX = 0;
    rawData_.SpeedY = 0;
    rawData_.SpeedAngle = 0;
    rawData_.EnableCharge = true;
    rawData_.IP[0] = uint8_t(192); 
    rawData_.IP[1] = uint8_t(168);
    rawData_.IP[2] = uint8_t(51);
    rawData_.IP[3] = uint8_t(245);
    //conexionActive_ = true;

    AGVDriver agvdriver("192.168.51.56", 7601);
    
    
    ssize_t bytes_sent;
    ros::spin();

    do
    {
        ROS_ERROR_STREAM("UDPOnShutdown Closing");
        ros::Duration(1).sleep();
        
        bytes_sent = sendto(agvdriver.sockfd, &rawData_, sizeof(rawData_), 0,
                                (struct sockaddr *)&agvdriver.address, sizeof(agvdriver.address));
        
        if (bytes_sent < 0)
        {
            perror("Error al enviar datos");
        }
        ros::Duration(0.1).sleep();
    } while (bytes_sent <= 0 && ros::isShuttingDown());
    

    

    // while(ros::isShuttingDown())
    // {
    //     ROS_ERROR_STREAM("UDPOnShutdown Closing");
        
    //     ssize_t bytes_sent = sendto(agvdriver.sockfd, &rawData_, sizeof(rawData_), 0,
    //                             (struct sockaddr *)&agvdriver.address, sizeof(agvdriver.address));
        
    //     if (bytes_sent < 0)
    //     {
    //         perror("Error al enviar datos");
    //     }
    //     //ros::Duration(10).sleep();
    // } 
    
    return 0;
}