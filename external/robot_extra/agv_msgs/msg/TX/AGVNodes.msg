int16 TargetStation #byte [1-2], int16 
bool EnableSound #byte.bit 8.6, bool
int16 SafetyStatus #byte [3-4], int
bool SaveNodeConfirmation #byte.bit 8.7, bool
int16 NodeQuantity #byte [9-10], int    
float32[20] x #byte [11-90]  
float32[20] y #byte [91-170]  
int16[20] angle #byte [171-210]
bool VelocityControl #byte.bit 223.0, bool