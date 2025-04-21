# message for receive data from AGV TX (info)
uint8 Watchdog1 #byte 0, heartbeat like autoincremental and resets at 255
int8 Battery #byte 1 , % of battery
int16 CurrentStation #byte [2-3],int 2 bytes, actual node where the agv is
int16 TargetStation #byte [4-5],int 2 bytes, node where the agv is going
int16 CurrentElevation #byte [6-7],int 2 bytes, actual platform elevation
int32 ErrorCodeMotorB1 #byte [8-11],dint, error code from x motor
int32 ErrorCodeMotorB2 #byte [12-15],dint
int32 ErrorCodeMotorB3 #byte [16-19],dint
int32 ErrorCodeMotorB4 #byte [20-23],dint
int32 ErrorCodeMotorElevation #byte [24-27],dint, error code from elevation
float32 SpeedX #byte [28-31],real, x axis speed
float32 SpeedY #byte [32-35],real, y axis speed
float32 SpeedROT #byte [36-39],real, angular axis speed
float32 PosX #byte [40-43], real, actual x axis position
float32 PosY #byte [44-47], real, actual y axis position
float32 Rot #byte [48-51], real, actual angular position
bool AutoMode #byte.bit 52.0, bool, if agv is in automatic mode
bool ErrorExist #byte.bit 52.1, bool, if error exists
bool ErrorConditionExist #byte.bit 52.2, bool, if condition exists
bool BypassConditionExist #byte.bit 52.3, bool, if condition exists in bypass
bool ErrorConditionTranslation #byte.bit 52.4, bool,if translation condition exists
bool ErrorConditionElevation #byte.bit 52.5, bool,if elevation condition exists
bool ErrorConditionHeight #byte.bit 52.6, bool,if elevation condition exists
bool ActivateSound #byte.bit 52.7, bool, if sound is active
bool BypassErrorConditionTraslation #byte.bit 53.0, bool, if traslation condition bypass is active
bool BypassErrorConditionElevation #byte.bit 53.1, bool, if elevation condition bypass is active
bool BypassErrorConditionHeight #byte.bit 53.2, bool, if height condition bypass is active
bool SecurityRelayActive #byte.bit 53.3, bool, if security relay is active
bool ArmedVehicle #byte.bit 53.4, bool, if AGV is arm
bool SecurityOK #byte.bit 53.5, bool, if all security are OK
bool SecurityButtonActive #byte.bit 53.6, bool, if security button is ok
bool SecurityControllerActive #byte.bit 53.7, bool, if security button from the controller is active #bool por qué hay diferenciación entre la seta del mando y otra?
bool SecurityFrontLaserActive #byte.bit 54.0, bool, if front laser is detecting something in the security zone
bool SecurityBackLaserActive #byte.bit 54.1, bool, if back laser is detecting something in the security zone
bool BypassSecurityLaser #byte.bit 54.2, bool, if the bypass of the laser is active
bool OPMotorTraccionB1 #byte.bit 54.3, bool, if engines are operational
bool OPMotorTraccionB2 #byte.bit 54.4,bool
bool OPMotorTraccionB3 #byte.bit 54.5,bool
bool OPMotorTraccionB4 #byte.bit 54.6,bool
bool OKMotorTraccionB1 #byte.bit 54.7,bool, if engines are OK
bool OKMotorTraccionB2 #byte.bit 55.0,bool
bool OKMotorTraccionB3 #byte.bit 55.1,bool
bool OKMotorTraccionB4 #byte.bit 55.2,bool
bool OPMotorElevation #byte.bit 55.3,bool, if the elevation engine is operational
bool OKMotorElevation #byte.bit 55.4,bool, if the elevation motor is ok
bool empty1 #byte.bit 55.5,bool, empty value
bool ErrorEncoderB1 #byte.bit 55.6,bool, if _e of x engine has error
bool ErrorEncoderB2 #byte.bit 55.7,bool
bool ErrorEncoderB3 #byte.bit 56.0,bool
bool ErrorEncoderB4 #byte.bit 56.1,bool
bool ErrorEncoderElevation #byte.bit 56.2,bool, if _e of elevation has error
bool ErrorOutput #byte.bit 56.3,bool qué es una salida?
bool ErrorVBBX #byte.bit 56.4,bool, if any output has tension error
bool ErrorVBB0 #byte.bit 56.5,bool, if outputgroup x has tension errors
bool ErrorVBB1 #byte.bit 56.6,bool
bool ErrorVBB2 #byte.bit 56.7,bool
bool ErrorVBB3 #byte.bit 57.0,bool
bool ErrorOutputGroup0 #byte.bit 57.1,bool, if x output group has error
bool ErrorOutputGroup1 #byte.bit 57.2,bool
bool ErrorOutputGroup2 #byte.bit 57.3,bool
bool ErrorOutputGroup3 #byte.bit 57.4,bool
bool ErrorFrontCamera #byte.bit 57.5,bool, if frontal camera has error
bool ErrorBackCamera #byte.bit 57.6,bool, if back camera has error
bool empty2 #byte.bit 57.7,bool, empty value
bool empty3 #byte.bit 58.0,bool, empty value
bool ErrorLedsController #byte.bit 58.1,bool, if the led controller has error
bool ErrorControllerRadio #byte.bit 58.2,bool, if the radio controller has error
bool ErrorComWIIQ #byte.bit 58.3,bool,if the wiip comunication has error
bool ErrorEDM #byte.bit 58.4,bool, if a securiy error exists
bool ErrorCanExist #byte.bit 58.5,bool, if a comunication error happends with can
bool WarningLowBattery #byte.bit 58.6,bool, warning if battery is low, at 20%
bool ErrorLowBattery #byte.bit 58.7,bool, error if battery is low, at 5%
bool ChargingBattery #byte.bit 59.0,bool, if the agv is charging
bool PositiveBatteryCurrent #byte.bit 59.1,bool, if the battery current is positive or negative
bool CenteredStop #byte.bit 59.2,bool, if the agv is centered about the code
bool FrontObjectDetected #byte.bit 59.3,bool, if the front camera detects a code
bool BackObjectDetected #byte.bit 59.4,bool, if the back camera detects a code
bool SecurityButtonActive1 #byte.bit 59.5,bool, if any security device is preshed
bool SecurityButtonActive2 #byte.bit 59.6,bool, if any security device is preshed
bool ElevationUp #byte.bit 59.7,bool, if the platform is up
bool ElevationDown #byte.bit 60.0,bool, if the platform is up
bool BrakeZoneFrontLaserDetection #byte.bit 60.1,bool, if the front laser detects something in the brake zone
bool StopZoneFrontLaserDetection #byte.bit 60.2,bool, if the front laser detects something in the stop parade
bool BrakeZoneBackLaserDetection #byte.bit 60.3,bool, if the back laser detects something in the brake zone
bool StopZoneBackLaserDetection #byte.bit 60.4,bool, if the back laser detects something in the stop zone
bool ClosetComunication #byte.bit 60.5,bool, if the agv has communication with the API
bool AGVLocated #byte.bit 60.6,bool, if the agv is located about bluetics
bool Rearm #byte.bit 60.7,bool, if the rearm button is preshed
bool UpperElevationLimit #byte.bit 61.0,bool, mechanic upper limit
bool LowerElevationLimit #byte.bit 61.1,bool, mechanic lower limit
bool empty4 #byte.bit 61.2,bool, empty value
bool empty5 #byte.bit 61.3,bool, empty value
bool RemoteSecurityButtonActive #byte.bit 61.4,bool, if the remote security is preshed
bool VehicleSecurityButtonActive #byte.bit 61.5,bool, is any security device is preshed
bool empty6 #byte.bit 61.6,bool, empty value
bool empty7 #byte.bit 61.7,bool, empty value
bool OutSFSafetyOutput #byte.bit 62.0,bool, if it false = contractor failure
bool OutSFSafetyOK #byte.bit 62.1,bool, if the agv is operational
bool SecurityButtonActive3 #byte.bit 62.2,bool, empty value
bool SecurityButtonActive4 #byte.bit 62.3,bool, empty value
bool empty10 #byte.bit 62.4,bool, empty value
bool empty11 #byte.bit 62.5,bool, empty value
bool empty12 #byte.bit 62.6,bool, empty value
bool empty13 #byte.bit 62.7,bool, empty value
int8 BatteryCurrent #byte 63, int8, value of the battery current
float32 BatteryVoltage #bytes [64-67],real, battery tension
bool empty14 #byte.bit 62.4,bool, empty value
bool empty15 #byte.bit 62.5,bool, empty value
bool empty16 #byte.bit 62.6,bool, empty value
bool empty17 #byte.bit 62.7,bool, empty value
bool empty18 #byte.bit 62.4,bool, empty value
bool empty19 #byte.bit 62.5,bool, empty value
bool empty20 #byte.bit 62.6,bool, empty value
bool empty21 #byte.bit 62.7,bool, empty value
bool empty22 #byte.bit 62.4,bool, empty value
bool empty23 #byte.bit 62.5,bool, empty value
bool empty24 #byte.bit 62.6,bool, empty value
bool empty25 #byte.bit 62.7,bool, empty value
bool empty26 #byte.bit 62.4,bool, empty value
bool empty27 #byte.bit 62.5,bool, empty value
bool empty28 #byte.bit 62.6,bool, empty value
bool empty29 #byte.bit 62.7,bool, empty value
int8 empty30
int8 empty31
int8 empty32
uint8 Watchdog2 #byte 70, heartbeat like autoincremental and resets at 255