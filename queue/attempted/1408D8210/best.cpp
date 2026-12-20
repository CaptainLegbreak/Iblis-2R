#include <math.h>

// A rotation as x, y, z, w.
struct Quat_1408D8210
{
    float x, y, z, w;
};
extern const Quat_1408D8210 g_000000014165BDC0;   // 0x000000014165BDC0

// Camera settings with their defaults; exposure is derived from the exposure value.
struct CameraSettings_1408D8210
{
    char pad000[0x100];                     // 0x000
    int nMode;                              // 0x100
    float fDistance;                        // 0x104
    float fPitch;                           // 0x108
    char pad10C[0xC];                       // 0x10C
    bool bOverride;                         // 0x118
    Quat_1408D8210 tRotation;               // 0x11C
    float fFov;                             // 0x12C
    float fExposureValue;                   // 0x130
    float fExposure;                        // 0x134
    float afTint[4];                        // 0x138
    float fNear;                            // 0x148
    float fFar;                             // 0x14C
    float f150;                             // 0x150
    float fShadowRange;                     // 0x154
    float f158;                             // 0x158
    int n15C;                               // 0x15C
    bool bFirst;                            // 0x160
    bool bSecond;                           // 0x161

    CameraSettings_1408D8210();

    void SetExposureValue(float fValue)
    {
        fExposureValue = fValue;
        fExposure = 0.18f / (powf(2.0f, fValue) * 10.0f / 65.0f);
    }
};

// 0x00000001408D8210
CameraSettings_1408D8210::CameraSettings_1408D8210()
{
    bOverride = false;
    tRotation = g_000000014165BDC0;
    nMode = 0;
    fDistance = 5.0f;
    fPitch = -15.0f;
    fFov = 45.0f;
    afTint[0] = 1.0f;
    afTint[1] = 1.0f;
    afTint[2] = 1.0f;
    afTint[3] = 1.0f;
    fNear = 10.0f;
    fFar = 10000.0f;
    f150 = 0.0f;
    fShadowRange = 2048.0f;
    f158 = 0.0f;
    n15C = 0;
    bFirst = true;
    bSecond = true;
    SetExposureValue(15.0f);
}
