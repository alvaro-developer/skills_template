#include <ros/ros.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>
#include <cstdlib>

/*
   @brief Header definition for the UDP class connector. 
*/
class AGVDriver
{
public:
    // Used for describe the socket.
    struct sockaddr_in address;
    // The ip needed for the socket.
    char *ip;
    char *localhost_ip;
    int port;
    int sockfd;

    /*
        @brief Creates a new UDP socket for interact with the AGV.
        @param std::string IP from the host to create the socket.
        @param int Port from the host. 
    */
    AGVDriver(std::string ipentry, int portentry);

    /*
        @brief Closes the actual socket and create it again. 
    */
    void reconnect();
};