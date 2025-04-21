#msg about AGV battery 

int8 Battery #byte 1 , % of battery
bool WarningLowBattery #byte.bit 58.6,bool, warning if battery is low
bool ErrorLowBattery #byte.bit 58.7,bool, error if battery is low
bool ChargingBattery #byte.bit 59.0,bool, if the agv is charging
bool PositiveBatteryCurrent #byte.bit 59.1,bool, if the battery current is positive or negative
int8 BatteryCurrent #byte 63, int8, value of the battery current
float32 BatteryVoltage #bytes [64-67],real, battery tension