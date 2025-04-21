# message for interact with the AGV robot
uint16 Watchdog1 #byte 0, bool  
int16 TargetStation #byte [1-2], int16  
int16 SafetyStatus #byte [3-4], int16
float32 Speed #byte 5, uint -> Rescribir como (float) m/s (que luego se mandan X/0.5 * 100)
int16 ElevMax #byte [6-7], int   
bool ElevUp #byte.bit 8.0, bool   
bool ElevDown #byte.bit 8.1, bool  
bool ResetSafety #byte.bit 8.2, bool  
bool EnableMovement #byte.bit 8.3, bool  
bool EnableElevation #byte.bit 8.4, bool  
bool Center_Order #byte.bit 8.5, bool  
bool EnableSound #byte.bit 8.6, bool  
bool SaveNodeConfirmation #byte.bit 8.7, bool  
int16 NodeQuantity #byte [9-10], int    
float32[20] x #byte [11-90]  
float32[20] y #byte [91-170]  
int16[20] angle #byte [171-210]
float32 SpeedX #byte [211-214], real
float32 SpeedY #byte [215-218], real  
float32 SpeedAngle #byte [219-222], real  
bool VelocityControl #byte.bit 223.0, bool 
bool EnableCharge #byte.bit 223.1, bool 
bool empty2 #byte.bit 223.2, bool 
bool empty3 #byte.bit 223.3, bool 
bool empty4 #byte.bit 223.4, bool 
bool empty5 #byte.bit 223.5, bool 
bool empty6 #byte.bit 223.6, bool 
bool empty7 #byte.bit 223.7, bool 
uint8[4] IP  #byte.bit 224:227 int
int16 empty9
uint16 Watchdog2 #last byte 230