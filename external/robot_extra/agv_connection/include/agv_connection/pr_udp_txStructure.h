#include <bitset>
#include <iostream>

#pragma pack(1)
struct rawTX
{
    uint8_t Watchdog1;             // byte [0]
    int16_t TargetStation;         // byte [1-2],int 2 bytes, actual node where the agv is
    int16_t SafetyStatus;          // byte [3-4], int
    uint8_t Speed;                 // byte 5, uint 0-100% (30m/min)
    int16_t ElevMax;               // byte [6-7], int
    bool ElevUp : 1;               // byte.bit 8.0, bool
    bool ElevDown : 1;             // byte.bit 8.1, bool
    bool ResetSafety : 1;          // byte.bit 8.2, bool
    bool EnableMovement : 1;       // byte.bit 8.3, bool
    bool EnableElevation : 1;      // byte.bit 8.4, bool
    bool Center_Order : 1;         // byte.bit 8.5, bool
    bool EnableSound : 1;          // byte.bit 8.6, bool
    bool SaveNodeConfirmation : 1; // byte.bit 8.7, bool
    int16_t NodeQuantity;          // byte [9-10], int
    int32_t x[20];                 // byte [11-90], real * 1000 (envía int)
    int32_t y[20];                 // byte [91-170], real * 1000 (envía int)
    int16_t angle[20];             // byte [171-210] <0, 360>
    float SpeedX;                  // byte [211-214], real * 1000 (envía int)
    float SpeedY;                  // byte [215-218], real * 1000 (envía int)
    float SpeedAngle;              // byte [219-222], real * 1000 (envía int)
    bool VelocityControl : 1;      // byte.bit 223.0, bool
    bool EnableCharge : 1;         // byte.bit 223.1, bool
    bool empty2 : 1;               // byte.bit 223.2, bool
    bool empty3 : 1;               // byte.bit 223.3, bool
    bool empty4 : 1;               // byte.bit 223.4, bool
    bool empty5 : 1;               // byte.bit 223.5, bool
    bool empty6 : 1;               // byte.bit 223.6, bool
    bool empty7 : 1;               // byte.bit 223.7, bool
    uint8_t IP[4];                 // byte.bit 224, int8 (ip[0].ip[1].ip[2].ip[3])
    int16_t empty9;                // byte.bit 228:229, bool
    uint8_t Watchdog2;             // last byte 230
};
#pragma pack()