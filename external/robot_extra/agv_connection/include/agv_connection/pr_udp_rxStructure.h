#include <bitset>
#include <iostream>

struct rawRX
{
    uint8_t Watchdog1;                       // byte 0, heartbeat like autoincremental and resets at 255
    int8_t Battery;                          // byte 1 , % of battery
    int16_t CurrentStation;                  // byte [2-3],int 2 bytes, actual node where the agv is
    int16_t TargetStation;                   // byte [4-5],int 2 bytes, node where the agv is going
    int16_t CurrentElevation;                 // byte [6-7],int 2 bytes, actual platform elevation
    int32_t ErrorCodeMotorB1;                // byte [8-11],dint, error code from x motor
    int32_t ErrorCodeMotorB2;                // byte [12-15],dint
    int32_t ErrorCodeMotorB3;                // byte [16-19],dint
    int32_t ErrorCodeMotorB4;                // byte [20-23],dint
    int32_t ErrorCodeMotorElevation;         // byte [24-27],dint, error code from elevation
    float SpeedX;                            // byte [28-31], (nos llega double32) real, x axis speed <m/s>
    float SpeedY;                            // byte [32-35], (nos llega double32) real, y axis speed <m/s>
    float SpeedROT;                          // byte [36-39], (nos llega double32) real, angular axis speed <rad/s>
    float PosX;                              // byte [40-43], (nos llega double32) real, actual x axis position <m>
    float PosY;                              // byte [44-47], (nos llega double32) real, actual y axis position <m>
    float Rot;                               // byte [48-51], (nos llega double32) real, actual angular position <0,360>
    bool AutoMode : 1;                       // byte.bit 52.0, std::bitset<1>, if agv is in automatic mode
    bool ErrorExist : 1;                     // byte.bit 52.1, std::bitset<1>, if error exists
    bool ErrorConditionExist : 1;            // byte.bit 52.2, std::bitset<1>, if condition exists
    bool BypassConditionExist : 1;           // byte.bit 52.3, std::bitset<1>, if condition exists in bypass
    bool ErrorConditionTranslation : 1;      // byte.bit 52.4, std::bitset<1>,if translation condition exists
    bool ErrorConditionElevation : 1;        // byte.bit 52.5, std::bitset<1>,if elevation condition exists
    bool ErrorConditionHeight : 1;           // byte.bit 52.6, std::bitset<1>,if elevation condition exists
    bool ActivateSound : 1;                  // byte.bit 52.7, std::bitset<1>, if sound is active
    bool BypassErrorConditionTraslation : 1; // byte.bit 53.0, std::bitset<1>, if traslation condition bypass is active
    bool BypassErrorConditionElevation : 1;  // byte.bit 53.1, std::bitset<1>, if elevation condition bypass is active
    bool BypassErrorConditionHeight : 1;     // byte.bit 53.2, std::bitset<1>, if height condition bypass is active
    bool SecurityRelayActive : 1;            // byte.bit 53.3, std::bitset<1>, if security relay is active
    bool ArmedVehicle : 1;                   // byte.bit 53.4, std::bitset<1>, if AGV is arm
    bool SecurityOK : 1;                     // byte.bit 53.5, std::bitset<1>, if all security are OK
    bool SecurityButtonActive : 1;           // byte.bit 53.6, std::bitset<1>, if security button is pressed
    bool SecurityControllerActive : 1;       // byte.bit 53.7, std::bitset<1>, if security button from the controller is active : 1;//std::bitset<1> por qué hay diferenciación entre la seta del mando y otra?
    bool SecurityFrontLaserActive : 1;       // byte.bit 54.0, std::bitset<1>, if front laser is detecting something in the security zone
    bool SecurityBackLaserActive : 1;        // byte.bit 54.1, std::bitset<1>, if back laser is detecting something in the security zone
    bool BypassSecurityLaser : 1;            // byte.bit 54.2, std::bitset<1>, if the bypass of the laser is active
    bool OPMotorTraccionB1 : 1;              // byte.bit 54.3, std::bitset<1>, if engines are operational
    bool OPMotorTraccionB2 : 1;              // byte.bit 54.4,std::bitset<1>
    bool OPMotorTraccionB3 : 1;              // byte.bit 54.5,std::bitset<1>
    bool OPMotorTraccionB4 : 1;              // byte.bit 54.6,std::bitset<1>
    bool OKMotorTraccionB1 : 1;              // byte.bit 54.7,std::bitset<1>, if engines are OK
    bool OKMotorTraccionB2 : 1;              // byte.bit 55.0,std::bitset<1>
    bool OKMotorTraccionB3 : 1;              // byte.bit 55.1,std::bitset<1>
    bool OKMotorTraccionB4 : 1;              // byte.bit 55.2,std::bitset<1>
    bool OPMotorElevation : 1;               // byte.bit 55.3,std::bitset<1>, if the elevation engine is operational
    bool OKMotorElevation : 1;               // byte.bit 55.4,std::bitset<1>, if the elevation motor is ok
    bool empty1 : 1;                         // byte.bit 55.5,std::bitset<1>, empty value
    bool ErrorEncoderB1 : 1;                 // byte.bit 55.6,std::bitset<1>, if _e of x engine has error
    bool ErrorEncoderB2 : 1;                 // byte.bit 55.7,std::bitset<1>
    bool ErrorEncoderB3 : 1;                 // byte.bit 56.0,std::bitset<1>
    bool ErrorEncoderB4 : 1;                 // byte.bit 56.1,std::bitset<1>
    bool ErrorEncoderElevation : 1;          // byte.bit 56.2,std::bitset<1>, if _e of elevation has error
    bool ErrorOutput : 1;                    // byte.bit 56.3,std::bitset<1> qué es una salida?
    bool ErrorVBBX : 1;                      // byte.bit 56.4,std::bitset<1>, if any output has tension error
    bool ErrorVBB0 : 1;                      // byte.bit 56.5,std::bitset<1>, if outputgroup x has tension errors
    bool ErrorVBB1 : 1;                      // byte.bit 56.6,std::bitset<1>
    bool ErrorVBB2 : 1;                      // byte.bit 56.7,std::bitset<1>
    bool ErrorVBB3 : 1;                      // byte.bit 57.0,std::bitset<1>
    bool ErrorOutputGroup0 : 1;              // byte.bit 57.1,std::bitset<1>, if x output group has error
    bool ErrorOutputGroup1 : 1;              // byte.bit 57.2,std::bitset<1>
    bool ErrorOutputGroup2 : 1;              // byte.bit 57.3,std::bitset<1>
    bool ErrorOutputGroup3 : 1;              // byte.bit 57.4,std::bitset<1>
    bool ErrorFrontCamera : 1;               // byte.bit 57.5,std::bitset<1>, if frontal camera has error
    bool ErrorBackCamera : 1;                // byte.bit 57.6,std::bitset<1>, if back camera has error
    bool empty2 : 1;                         // byte.bit 57.7,std::bitset<1>, empty value
    bool empty3 : 1;                         // byte.bit 58.0,std::bitset<1>, empty value
    bool ErrorLedsController : 1;            // byte.bit 58.1,std::bitset<1>, if the led controller has error
    bool ErrorControllerRadio : 1;           // byte.bit 58.2,std::bitset<1>, if the radio controller has error
    bool ErrorComWIIQ : 1;                   // byte.bit 58.3,std::bitset<1>,if the wiip comunication has error
    bool ErrorEDM : 1;                       // byte.bit 58.4,std::bitset<1>, if a securiy error exists
    bool ErrorCanExist : 1;                  // byte.bit 58.5,std::bitset<1>, if a comunication error happends with can
    bool WarningLowBattery : 1;              // byte.bit 58.6,std::bitset<1>, warning if battery is low, at 20%
    bool ErrorLowBattery : 1;                // byte.bit 58.7,std::bitset<1>, error if battery is low, at 5%
    bool ChargingBattery : 1;                // byte.bit 59.0,std::bitset<1>, if the agv is charging
    bool PositiveBatteryCurrent : 1;         // byte.bit 59.1,std::bitset<1>, if the battery current is positive or negative
    bool CenteredStop : 1;                   // byte.bit 59.2,std::bitset<1>, if the agv is centered about the code
    bool FrontObjectDetected : 1;            // byte.bit 59.3,std::bitset<1>, if the front camera detects a code
    bool BackObjectDetected : 1;             // byte.bit 59.4,std::bitset<1>, if the back camera detects a code
    bool SecurityButtonActive1 : 1;          // byte.bit 59.5,std::bitset<1>, if any security device is preshed
    bool SecurityButtonActive2 : 1;          // byte.bit 59.6,std::bitset<1>, if any security device is preshed
    bool ElevationUp : 1;                    // byte.bit 59.7,std::bitset<1>, if the platform is up
    bool ElevationDown : 1;                  // byte.bit 60.0,std::bitset<1>, if the platform is up
    bool BrakeZoneFrontLaserDetection : 1;   // byte.bit 60.1,std::bitset<1>, if the front laser detects something in the brake zone
    bool StopZoneFrontLaserDetection : 1;    // byte.bit 60.2,std::bitset<1>, if the front laser detects something in the stop parade
    bool BrakeZoneBackLaserDetection : 1;    // byte.bit 60.3,std::bitset<1>, if the back laser detects something in the brake zone
    bool StopZoneBackLaserDetection : 1;     // byte.bit 60.4,std::bitset<1>, if the back laser detects something in the stop zone
    bool ClosetComunication : 1;             // byte.bit 60.5,std::bitset<1>, if the agv has communication with the API
    bool AGVLocated : 1;                     // byte.bit 60.6,std::bitset<1>, if the agv is located about bluetics
    bool Rearm : 1;                          // byte.bit 60.7,std::bitset<1>, if the rearm button is preshed
    bool UpperElevationLimit : 1;            // byte.bit 61.0,std::bitset<1>, mechanic upper limit
    bool LowerElevationLimit : 1;            // byte.bit 61.1,std::bitset<1>, mechanic lower limit
    bool empty4 : 1;                         // byte.bit 61.2,std::bitset<1>, empty value
    bool empty5 : 1;                         // byte.bit 61.3,std::bitset<1>, empty value
    bool RemoteSecurityButtonActive : 1;     // byte.bit 61.4,std::bitset<1>, if the remote security is preshed
    bool VehicleSecurityButtonActive : 1;    // byte.bit 61.5,std::bitset<1>, is any security device is preshed
    bool empty6 : 1;                         // byte.bit 61.6,std::bitset<1>, empty value
    bool empty7 : 1;                         // byte.bit 61.7,std::bitset<1>, empty value
    bool OutSFSafetyOutput : 1;              // byte.bit 62.0,std::bitset<1>, if it false = contractor failure
    bool OutSFSafetyOK : 1;                  // byte.bit 62.1,std::bitset<1>, if the agv is operational
    bool SecurityButtonActive3 : 1;          // byte.bit 62.2,std::bitset<1>, empty value
    bool SecurityButtonActive4 : 1;          // byte.bit 62.3,std::bitset<1>, empty value
    bool empty10 : 1;                        // byte.bit 62.4,std::bitset<1>, empty value
    bool empty11 : 1;                        // byte.bit 62.5,std::bitset<1>, empty value
    bool empty12 : 1;                        // byte.bit 62.6,std::bitset<1>, empty value
    bool empty13 : 1;                        // byte.bit 62.7,std::bitset<1>, empty value
    int8_t BatteryCurrent;                   // byte 63, int8_t, value of the battery current
    float BatteryVoltage;                    // bytes [64-67], (nos llega double32) real, battery tension
    bool empty14 : 1;                        // byte.bit 62.4,std::bitset<1>, empty value
    bool empty15 : 1;                        // byte.bit 62.5,std::bitset<1>, empty value
    bool empty16 : 1;                        // byte.bit 62.6,std::bitset<1>, empty value
    bool empty17 : 1;                        // byte.bit 62.7,std::bitset<1>, empty value
    bool empty18 : 1;                        // byte.bit 62.4,std::bitset<1>, empty value
    bool empty19 : 1;                        // byte.bit 62.5,std::bitset<1>, empty value
    bool empty20 : 1;                        // byte.bit 62.6,std::bitset<1>, empty value
    bool empty21 : 1;                        // byte.bit 62.7,std::bitset<1>, empty value
    bool empty22 : 1;                        // byte.bit 62.4,std::bitset<1>, empty value
    bool empty23 : 1;                        // byte.bit 62.5,std::bitset<1>, empty value
    bool empty24 : 1;                        // byte.bit 62.6,std::bitset<1>, empty value
    bool empty25 : 1;                        // byte.bit 62.7,std::bitset<1>, empty value
    bool empty26 : 1;                        // byte.bit 62.4,std::bitset<1>, empty value
    bool empty27 : 1;                        // byte.bit 62.5,std::bitset<1>, empty value
    bool empty28 : 1;                        //;//byte.bit 62.6,std::bitset<1>, empty value
    bool empty29 : 1;                        // ;//byte.bit 62.7,std::bitset<1>, empty value
    int8_t empty30;
    int8_t empty31;
    int8_t empty32;
    uint8_t Watchdog2; // ;//byte 70, heartbeat like autoincremental and resets at 255
};