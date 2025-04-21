#include "ros/ros.h"
#include <tf/transform_broadcaster.h>
#include <tf2/LinearMath/Quaternion.h>
#include <tf2/convert.h>
#include "../include/agv_connection/pr_udp_connector.h"
#include "../include/agv_connection/pr_udp_rxStructure.h"

#include <actionlib/server/simple_action_server.h>
// including AGVRX messages
#include <agv_msgs/AGVRX.h> //used for give recvfrom the structure that it will return
#include <agv_msgs/AGVUDPAction.h>
#include <agv_msgs/AGVSystemInfo.h>
// #include <agv_msgs/AGV.h>
#include <agv_msgs/AGVBattery.h>
#include <agv_msgs/AGVCamera.h>
#include <agv_msgs/AGVConditionError.h>
#include <agv_msgs/AGVControllerError.h>
#include <agv_msgs/AGVInfo.h>
#include <agv_msgs/AGVLaser.h>
#include <agv_msgs/AGVMotorErrors.h>
#include <agv_msgs/AGVOutputError.h>
#include <agv_msgs/AGVSecurity.h>
#include <agv_msgs/AGVTX.h>
#include <agv_msgs/AGVConfig.h>
#include <sensor_msgs/JointState.h>

#ifndef DEG2RAD
#define DEG2RAD(x) ((x) * 0.017453293)
#endif

class AGVRX
{
protected:
    ros::NodeHandle nh_;
    actionlib::SimpleActionServer<agv_msgs::AGVUDPAction> as_; // NodeHandle instance must be created before this line. Otherwise strange error occurs.
    std::string action_name_;
    // create messages that are used to published feedback/result
    agv_msgs::AGVUDPFeedback feedback_;
    agv_msgs::AGVUDPResult result_;
    bool conexionActive_ = false;
    uint8_t IP_[4];

    // if needed define the publisher and subscriber here
    ros::Publisher pub_battery_;
    ros::Publisher pub_camera_;
    ros::Publisher pub_conditionerror_;
    ros::Publisher pub_controllererror_;
    ros::Publisher pub_info_;
    ros::Publisher pub_laser_;
    ros::Publisher pub_motorerror_;
    ros::Publisher pub_outputerror_;
    ros::Publisher pub_security_;
    ros::Publisher pub_sysinfo_;
    ros::Publisher pub_state_;

    // msgs for fill and publish
    ros::Subscriber subconfig_;
    agv_msgs::AGVBattery agvbatterymsg_;
    agv_msgs::AGVCamera agvcameramsg_;
    agv_msgs::AGVConditionError agvconditionerrormsg_;
    agv_msgs::AGVControllerError agvcontrollermsg_;
    agv_msgs::AGVInfo agvinfomsg_;
    agv_msgs::AGVLaser agvlasermsg_;
    agv_msgs::AGVMotorErrors agvmotorerrormsg_;
    agv_msgs::AGVOutputError agvoutputerrormsg_;
    agv_msgs::AGVSecurity agvsecuritymsg_;
    agv_msgs::AGVSystemInfo agvsysteminfomsg_;
    sensor_msgs::JointState agvjointstatemsg_;

public:
    AGVRX(std::string name) : as_(nh_, name, boost::bind(&AGVRX::executeCB, this, _1), false),
                              action_name_(name)
    {
        as_.start();
        // if needed define the publisher and subscriber here
        subconfig_ = nh_.subscribe("tx/Config", 1000, &AGVRX::configCB, this);
        pub_battery_ = nh_.advertise<agv_msgs::AGVBattery>("rx/Battery", 1000, true);
        pub_camera_ = nh_.advertise<agv_msgs::AGVCamera>("rx/Camera", 1000, true);
        pub_conditionerror_ = nh_.advertise<agv_msgs::AGVConditionError>("rx/ConditionError", 1000, true);
        pub_controllererror_ = nh_.advertise<agv_msgs::AGVControllerError>("rx/ControllerError", 1000, true);
        pub_info_ = nh_.advertise<agv_msgs::AGVInfo>("rx/Info", 1000, true);
        pub_laser_ = nh_.advertise<agv_msgs::AGVLaser>("rx/Laser", 1000, true);
        pub_motorerror_ = nh_.advertise<agv_msgs::AGVMotorErrors>("rx/MotorError", 1000, true);
        pub_outputerror_ = nh_.advertise<agv_msgs::AGVOutputError>("rx/OutputError", 1000, true);
        pub_security_ = nh_.advertise<agv_msgs::AGVSecurity>("rx/Security", 1000, true);
        pub_sysinfo_ = nh_.advertise<agv_msgs::AGVSystemInfo>("rx/Sytem_Info", 1000, true);
        pub_state_ = nh_.advertise<sensor_msgs::JointState>("joint_state_raw", 1000, true);

        ROS_INFO("UDP RX server started");
    }

    ~AGVRX(void) {}

    void configCB(agv_msgs::AGVConfig::ConstPtr msg)
    {
        conexionActive_ = msg->UDPConexionActive;
        for (size_t i = 0; i < 4; i++)
        {
            IP_[i] = msg->IP[i];
        }
    }

    void publishTF(float X, float Y, float Z, float Rot)
    {
        static tf::TransformBroadcaster br;
        tf::Transform transform;

        // Define la posición de la TF
        transform.setOrigin(tf::Vector3(X, Y, 0.0));

        // Crea una rotación en el eje Z (yaw) a partir del ángulo en radianes
        tf::Quaternion q;
        q.setRPY(0, 0, DEG2RAD(Rot));
        transform.setRotation(q);

        // Publica la TF
        br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "world_link", "agv_link"));

        // Define la posición de la TF
        transform.setOrigin(tf::Vector3(0, 0, Z));
        q.setRPY(0, 0, DEG2RAD(0));
        transform.setRotation(q);
        // Publica la TF
        br.sendTransform(tf::StampedTransform(transform, ros::Time::now(), "agv_link", "elevator_link"));
    }

    void executeCB(const agv_msgs::AGVUDPGoalConstPtr &goal) // add GoalConstPtr after action file name
    {
        // this block is needed to handle cancelation during processing
        bool success = true; // init sucess of action
        bool reconecting = true;

        if (goal->port == 0)
        {
            ROS_INFO("Aborted: please have a valid port");
        }
        else
        {
            if (as_.isPreemptRequested() || !ros::ok()) // handle action cancel
            {
                ROS_INFO("%s: Preempted", action_name_.c_str());
                // set the action state to preempted
                as_.setPreempted();
                success = false;
            }

            // your code
            const char *rosIp = std::getenv("ROS_IP");
            if (rosIp == nullptr)
            {
                ROS_INFO("ROS_IP no está definido en las variables de entorno.");
            }

            std::string localhost = rosIp; // "192.168.51.245"

            AGVDriver agvdriver(localhost, goal->port);
            rawRX rawData;
            ros::Rate loop_rate(goal->rate);
            int lastWatchdog = -1;
            ros::Time stamp = ros::Time::now();
            ros::Time last_timemsg = ros::Time::now();
            ros::Time timemsg = ros::Time::now();
            ros::Duration laststamp;
            uint8_t lostPackages;

            // Control de timeout
            struct timeval tv;
            // tv.tv_sec = 0;
            // tv.tv_usec = 100;
            tv.tv_sec = 1;
            tv.tv_usec = 0;
            setsockopt(agvdriver.sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&tv, sizeof tv);

            std::cout << ":: Nodo de lectura iniciado       ::" << std::endl;
            std::cout << ":: Esperando dirección de lectura ::" << std::endl;

            while (ros::ok() && !conexionActive_)
            {
                ros::Duration(0.1).sleep();
            }
            std::cout << ":: " << int(IP_[0]) << "." << int(IP_[1]) << "." << int(IP_[2]) << "." << int(IP_[3])
                      << "<->" << goal->ip << " ::" << std::endl;

            // Serializing msg for receive it
            char buffer[sizeof(rawData)];
            memcpy(buffer, &rawData, sizeof(rawData));

            while (ros::ok() && conexionActive_)
            {
                stamp = ros::Time::now();
                timemsg = ros::Time::now();

                ssize_t num_bytes = recv(agvdriver.sockfd, buffer, sizeof(buffer) - 1, 0);
                ros::Duration cicleTime = ros::Time::now() - stamp;

                if ((num_bytes > 0))
                {
                    memcpy(&rawData, buffer, sizeof(rawData));
                    // Aquí puedes procesar los datos recibidos como desees

                    lostPackages = rawData.Watchdog1 - lastWatchdog - 1;
                    last_timemsg = timemsg;
                    if (reconecting)
                        std::cout << ":: Conected!                      ::" << std::endl;
                    reconecting = false;
                }
                else
                {
                    if (lostPackages + 1 > 0)
                        lostPackages += 1;
                }

                if (((timemsg - last_timemsg).toSec() > 5) && !(reconecting))
                {
                    ROS_INFO("Lost conexion :: Time out of 5s");
                    ROS_INFO("Reconnecting.");
                    reconecting = true;
                }

                if (((lastWatchdog != rawData.Watchdog1) && (rawData.Watchdog1 != rawData.Watchdog2)) || (lastWatchdog = -1))
                {
                    lastWatchdog = rawData.Watchdog1;
                    // filling the battery msgs
                    agvbatterymsg_.Battery = rawData.Battery;
                    agvbatterymsg_.BatteryCurrent = rawData.BatteryCurrent;
                    agvbatterymsg_.BatteryVoltage = rawData.BatteryVoltage;
                    agvbatterymsg_.ChargingBattery = rawData.ChargingBattery;
                    agvbatterymsg_.ErrorLowBattery = rawData.ErrorLowBattery;
                    agvbatterymsg_.PositiveBatteryCurrent = rawData.PositiveBatteryCurrent;
                    agvbatterymsg_.WarningLowBattery = rawData.WarningLowBattery;

                    // filling the camera msg
                    agvcameramsg_.BackObjectDetected = rawData.BackObjectDetected;
                    agvcameramsg_.ErrorBackCamera = rawData.ErrorBackCamera;
                    agvcameramsg_.ErrorFrontCamera = rawData.ErrorFrontCamera;
                    agvcameramsg_.FrontObjectDetected = rawData.FrontObjectDetected;

                    // filling the condition error msg
                    agvconditionerrormsg_.BypassConditionExist = rawData.BypassConditionExist;
                    agvconditionerrormsg_.BypassErrorConditionElevation = rawData.BypassErrorConditionElevation;
                    agvconditionerrormsg_.BypassErrorConditionHeight = rawData.BypassErrorConditionHeight;
                    agvconditionerrormsg_.BypassErrorConditionTraslation = rawData.BypassErrorConditionTraslation;
                    agvconditionerrormsg_.ErrorConditionElevation = rawData.ErrorConditionElevation;
                    agvconditionerrormsg_.ErrorConditionExist = rawData.ErrorConditionExist;
                    agvconditionerrormsg_.ErrorConditionHeight = rawData.ErrorConditionHeight;
                    agvconditionerrormsg_.ErrorConditionTranslation = rawData.ErrorConditionTranslation;

                    // filling the controller msg
                    agvcontrollermsg_.ClosetComunication = rawData.ClosetComunication;
                    agvcontrollermsg_.ErrorCanExist = rawData.ErrorCanExist;
                    agvcontrollermsg_.ErrorComWIIQ = rawData.ErrorComWIIQ;
                    agvcontrollermsg_.ErrorControllerRadio = rawData.ErrorControllerRadio;
                    agvcontrollermsg_.ErrorEDM = rawData.ErrorEDM;
                    agvcontrollermsg_.ErrorLedsController = rawData.ErrorLedsController;

                    // filling the info msg
                    agvinfomsg_.ActivateSound = rawData.ActivateSound;
                    agvinfomsg_.CurrentElevation = rawData.CurrentElevation;
                    agvinfomsg_.CurrentStation = rawData.CurrentStation;
                    agvinfomsg_.AGVLocated = rawData.AGVLocated;
                    agvinfomsg_.ArmedVehicle = rawData.ArmedVehicle;
                    agvinfomsg_.AutoMode = rawData.AutoMode;
                    agvinfomsg_.CenteredStop = rawData.CenteredStop;
                    agvinfomsg_.TargetStation = rawData.TargetStation;
                    agvinfomsg_.ElevationDown = rawData.ElevationDown;
                    agvinfomsg_.ElevationUp = rawData.ElevationUp;
                    agvinfomsg_.LowerElevationLimit = rawData.LowerElevationLimit;
                    agvinfomsg_.OutSFSafetyOK = rawData.OutSFSafetyOK;
                    agvinfomsg_.OutSFSafetyOutput = rawData.OutSFSafetyOutput;
                    agvinfomsg_.PosX = rawData.PosX;
                    agvinfomsg_.PosY = rawData.PosY;
                    agvinfomsg_.Rearm = rawData.Rearm;
                    agvinfomsg_.Rot = rawData.Rot;
                    agvinfomsg_.SpeedROT = rawData.SpeedROT;
                    agvinfomsg_.SpeedX = rawData.SpeedX;
                    agvinfomsg_.SpeedY = rawData.SpeedY;
                    agvinfomsg_.UpperElevationLimit = rawData.UpperElevationLimit;
                    agvinfomsg_.Watchdog1 = rawData.Watchdog1;
                    agvinfomsg_.Watchdog2 = rawData.Watchdog2;

                    // filling the laser msg
                    agvlasermsg_.BrakeZoneBackLaserDetection = rawData.BrakeZoneBackLaserDetection;
                    agvlasermsg_.BrakeZoneFrontLaserDetection = rawData.BrakeZoneFrontLaserDetection;
                    agvlasermsg_.StopZoneBackLaserDetection = rawData.StopZoneBackLaserDetection;
                    agvlasermsg_.StopZoneFrontLaserDetection = rawData.StopZoneFrontLaserDetection;

                    // filling the motor error msg
                    agvmotorerrormsg_.ErrorExist = rawData.ErrorExist;
                    agvmotorerrormsg_.ErrorCodeMotorB1 = rawData.ErrorCodeMotorB1;
                    agvmotorerrormsg_.ErrorCodeMotorB2 = rawData.ErrorCodeMotorB2;
                    agvmotorerrormsg_.ErrorCodeMotorB3 = rawData.ErrorCodeMotorB3;
                    agvmotorerrormsg_.ErrorCodeMotorB4 = rawData.ErrorCodeMotorB4;
                    agvmotorerrormsg_.ErrorCodeMotorElevation = rawData.ErrorCodeMotorElevation;
                    agvmotorerrormsg_.ErrorEncoderB1 = rawData.ErrorEncoderB1;
                    agvmotorerrormsg_.ErrorEncoderB2 = rawData.ErrorEncoderB2;
                    agvmotorerrormsg_.ErrorEncoderB3 = rawData.ErrorEncoderB3;
                    agvmotorerrormsg_.ErrorEncoderB4 = rawData.ErrorEncoderB4;
                    agvmotorerrormsg_.ErrorEncoderElevation = rawData.ErrorEncoderElevation;
                    agvmotorerrormsg_.OKMotorTraccionB1 = rawData.OKMotorTraccionB1;
                    agvmotorerrormsg_.OKMotorTraccionB2 = rawData.OKMotorTraccionB2;
                    agvmotorerrormsg_.OKMotorTraccionB3 = rawData.OKMotorTraccionB3;
                    agvmotorerrormsg_.OKMotorTraccionB4 = rawData.OKMotorTraccionB4;
                    agvmotorerrormsg_.OKMotorElevation = rawData.OKMotorElevation;
                    agvmotorerrormsg_.OPMotorTraccionB1 = rawData.OPMotorTraccionB1;
                    agvmotorerrormsg_.OPMotorTraccionB2 = rawData.OPMotorTraccionB2;
                    agvmotorerrormsg_.OPMotorTraccionB3 = rawData.OPMotorTraccionB3;
                    agvmotorerrormsg_.OPMotorTraccionB4 = rawData.OPMotorTraccionB4;
                    agvmotorerrormsg_.OPMotorElevation = rawData.OPMotorElevation;

                    // filling the output error msg
                    agvoutputerrormsg_.ErrorOutput = rawData.ErrorOutput;
                    agvoutputerrormsg_.ErrorOutputGroup0 = rawData.ErrorOutputGroup0;
                    agvoutputerrormsg_.ErrorOutputGroup1 = rawData.ErrorOutputGroup1;
                    agvoutputerrormsg_.ErrorOutputGroup2 = rawData.ErrorOutputGroup2;
                    agvoutputerrormsg_.ErrorOutputGroup3 = rawData.ErrorOutputGroup3;
                    agvoutputerrormsg_.ErrorVBB0 = rawData.ErrorVBB0;
                    agvoutputerrormsg_.ErrorVBB1 = rawData.ErrorVBB1;
                    agvoutputerrormsg_.ErrorVBB2 = rawData.ErrorVBB2;
                    agvoutputerrormsg_.ErrorVBB3 = rawData.ErrorVBB3;
                    agvoutputerrormsg_.ErrorVBBX = rawData.ErrorVBBX;

                    // filling the security msg
                    agvsecuritymsg_.BypassSecurityLaser = rawData.BypassSecurityLaser;
                    agvsecuritymsg_.RemoteSecurityButtonActive = rawData.RemoteSecurityButtonActive;
                    agvsecuritymsg_.SecurityBackLaserActive = rawData.SecurityBackLaserActive;
                    agvsecuritymsg_.SecurityButtonActive = rawData.SecurityButtonActive;
                    agvsecuritymsg_.SecurityButtonActive1 = rawData.SecurityButtonActive1;
                    agvsecuritymsg_.SecurityButtonActive2 = rawData.SecurityButtonActive2;
                    agvsecuritymsg_.SecurityButtonActive3 = rawData.SecurityButtonActive3;
                    agvsecuritymsg_.SecurityButtonActive4 = rawData.SecurityButtonActive4;
                    agvsecuritymsg_.SecurityControllerActive = rawData.SecurityControllerActive;
                    agvsecuritymsg_.SecurityFrontLaserActive = rawData.SecurityFrontLaserActive;
                    agvsecuritymsg_.SecurityOK = rawData.SecurityOK;
                    agvsecuritymsg_.SecurityRelayActive = rawData.SecurityRelayActive;
                    agvsecuritymsg_.VehicleSecurityButtonActive = rawData.VehicleSecurityButtonActive;

                    // filling the system_info msg
                    // agvsysteminfo.RXTotalDelay = cicleTime;
                    // agvsysteminfomsg_.comDelay = loop_rate.cycleTime();
                    agvsysteminfomsg_.comDelay = ros::Time::now() - last_timemsg;
                    agvsysteminfomsg_.lostPackages = lostPackages;

                    // publishing
                    pub_battery_.publish(agvbatterymsg_);
                    pub_camera_.publish(agvcameramsg_);
                    pub_conditionerror_.publish(agvconditionerrormsg_);
                    pub_controllererror_.publish(agvcontrollermsg_);
                    pub_info_.publish(agvinfomsg_);
                    pub_laser_.publish(agvlasermsg_);
                    pub_motorerror_.publish(agvmotorerrormsg_);
                    pub_outputerror_.publish(agvoutputerrormsg_);
                    pub_security_.publish(agvsecuritymsg_);
                    pub_sysinfo_.publish(agvsysteminfomsg_);

                    if (rawData.AGVLocated)
                    { 
                        publishTF(rawData.PosX, rawData.PosY, rawData.CurrentElevation / 1000.0, rawData.Rot);
                        agvjointstatemsg_.header.frame_id = "world_link";
                        agvjointstatemsg_.header.stamp = ros::Time::now();
                        agvjointstatemsg_.name = {"xaxis", "yaxis", "rotaxis"};
                        agvjointstatemsg_.position = {rawData.PosX, rawData.PosY, rawData.Rot};
                        agvjointstatemsg_.velocity = {rawData.SpeedX, rawData.SpeedY, rawData.SpeedROT};
                        pub_state_.publish(agvjointstatemsg_);
                    } 
                }

                loop_rate.sleep();
            }

            // This block is needed at the end to send success and result data
            if (success) // set sucess
            {
                ROS_INFO("%s: Succeeded", action_name_.c_str());
                // set the action state to succeeded
                as_.setSucceeded(result_);
            }
        }
    }
};

int main(int argc, char **argv)
{
    ros::init(argc, argv, "UDPrx");

    AGVRX name("UDPrx");
    ros::spin();

    return 0;
}