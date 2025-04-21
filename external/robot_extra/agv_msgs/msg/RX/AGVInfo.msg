#msg for generic infomation about

uint8 Watchdog1 #byte 0, heartbeat like
int16 CurrentStation #byte [2-3],int 2 bytes, actual node where the agv is
int16 TargetStation #byte [4-5],int 2 bytes, node where the agv is going
int16 CurrentElevation #byte [6-7],int 2 bytes, actual platform elevation
bool ActivateSound #byte.bit 52.7, bool, if sound is active
float32 SpeedX #byte [28-31],real, x axis speed
float32 SpeedY #byte [32-35],real, y axis speed
float32 SpeedROT #byte [36-39],real, angular axis speed
float32 PosX #byte [40-43], real, actual x axis position
float32 PosY #byte [44-47], real, actual y axis position
float32 Rot #byte [48-51], real, actual angular position
bool AutoMode #byte.bit 52.0, bool, if agv is in automatic mode
bool ArmedVehicle #byte.bit 53.4, bool, if AGV is arm
bool CenteredStop #byte.bit 59.2,bool, if the agv is centered about the code
bool ElevationUp #byte.bit 59.7,bool, if the platform is up
bool ElevationDown #byte.bit 60.0,bool, if the platform is down
bool AGVLocated #byte.bit 60.6,bool, if the agv is located about bluetics
bool Rearm #byte.bit 60.7,bool, if the rearm button is preshed
bool UpperElevationLimit #byte.bit 61.0,bool, mechanic upper limit
bool LowerElevationLimit #byte.bit 61.1,bool, mechanic lower limit
bool OutSFSafetyOutput #
bool OutSFSafetyOK #bool
uint8 Watchdog2 #last , heartbeat like