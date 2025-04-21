/*
    The agv_connector is the definition of the class.
    It only gives the tools for connect via UDP to the robot.
*/
#include "pr_udp_connector.h"

AGVDriver::AGVDriver(std::string ipentry, int portentry)
{
    // Casting the ipentry to ip that is char
    ip = new char[ipentry.length() + 1];
    std::strcpy(ip, ipentry.c_str());
    port = portentry;

    // Creating the socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        std::cerr << "Error creating the socket." << std::endl;
    }

    // Configuration of the server address
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = inet_addr(ip);

    // Binds the sockfd (new socket) to our address.
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        ROS_INFO("Error binding the socket.");
    }
}

void AGVDriver::reconnect()
{
    close(sockfd);
    // Creates the UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sockfd < 0)
    {
        std::cerr << "Error al crear el socket." << std::endl;
    }
    else
    {
        ROS_INFO("Reconected.");
    }

    // Asociates the socket with the ip given.
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        ROS_INFO("Error al asociar el socket");
        // exit(EXIT_FAILURE);
    }
}