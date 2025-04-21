#msg for motor errors

bool ErrorExist #detección general de un error

bool OPMotorTraccionB1 #si x motor está operativo
bool OPMotorTraccionB2
bool OPMotorTraccionB3
bool OPMotorTraccionB4
bool OPMotorElevation #si el motor de elevación está operativo

bool OKMotorTraccionB1 #si x motor esta OK
bool OKMotorTraccionB2 
bool OKMotorTraccionB3 
bool OKMotorTraccionB4
bool OKMotorElevation #si el motor de elevación está OK

int32 ErrorCodeMotorB1 #código de error de x motor
int32 ErrorCodeMotorB2
int32 ErrorCodeMotorB3
int32 ErrorCodeMotorB4
int32 ErrorCodeMotorElevation #código de error del elevador

bool ErrorEncoderB1 #si _e de x motor está en error
bool ErrorEncoderB2
bool ErrorEncoderB3
bool ErrorEncoderB4
bool ErrorEncoderElevation