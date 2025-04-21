# message for interact with the AGV robot with topic Config
int16 ElevMax #byte [6-7], int   
bool ResetSafety #byte.bit 8.2, bool  
bool EnableMovement #byte.bit 8.3, bool  
bool EnableElevation #byte.bit 8.4, bool  
bool Center_Order #byte.bit 8.5, bool  
bool EnableSound #byte.bit 8.6, bool  
bool SaveNodeConfirmation #byte.bit 8.7, bool  
int16 NodeQuantity #byte [9-10], int    
bool VelocityControl #byte.bit 223.0, bool 
bool EnableCharge #byte.bit 223.1, bool 
uint8[4] IP  #byte.bit 224:227 int
bool UDPConexionActive #internal variable