# message for interact with the AGV robot with NodeControl topic
int16 TargetStation #byte [1-2], int16  
int16 SafetyStatus #byte [3-4], int16 # SafetyStatus Distante de parada scaner 0,1,2,3,4 (0/0,100/100,200/250,200/500,500/1000) en mm, velocidad lenta 10%
float32 Speed #byte 5, uint -> Rescribir como (float) m/s (que luego se mandan X/0.5 * 100)
float32[20] x #byte [11-90]  
float32[20] y #byte [91-170]  
int16[20] angle #byte [171-210]