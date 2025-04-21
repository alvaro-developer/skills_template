#msg for AGV security devices

bool SecurityOK #byte.bit 53.5, bool, if all security are OK
bool SecurityRelayActive #byte.bit 53.3, bool, if security relay is active
bool SecurityButtonActive #byte.bit 53.6, bool, if security button is ok
bool SecurityControllerActive #byte.bit 53.7, bool, if security button from the controller is active #bool por qué hay diferenciación entre la seta del mando y otra?
bool SecurityFrontLaserActive #byte.bit 54.0, bool, if front laser is detecting something in the security zone
bool SecurityBackLaserActive #byte.bit 54.1, bool, if back laser is detecting something in the security zone
bool BypassSecurityLaser #byte.bit 54.2, bool, if the bypass of the laser is active
bool SecurityButtonActive1 #byte.bit 59.5,bool, if any security device is preshed
bool SecurityButtonActive2 #byte.bit 59.6,bool, if any security device is preshed
bool SecurityButtonActive3 #byte.bit 62.2,bool, empty value
bool SecurityButtonActive4 #byte.bit 62.3,bool, empty value
bool RemoteSecurityButtonActive #byte.bit 61.4,bool, if the remote security is preshed
bool VehicleSecurityButtonActive #byte.bit 61.5,bool, is any security device is preshed