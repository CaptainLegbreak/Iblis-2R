extern "C" float atanf(float);

struct Camera_1405F9FB0
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Camera_1405F9FB0* sub_0000000140872F80();      // 0x0000000140872F80

extern float g_0000000141E27028;               // 0x0000000141E27028

// Converts the camera value at +0x12C into a fraction of the view angle (twice atan 0.03, in degrees).
// 0x00000001405F9FB0
float sub_00000001405F9FB0()
{
    sub_000000014085BA30();
    float fAngle = atanf(0.03f);
    Camera_1405F9FB0* pCamera = sub_0000000140872F80();
    float fDegrees = (fAngle + fAngle) * 180.0f / 3.1415927f;
    return (1.0f - pCamera->fValue / fDegrees) * 10.0f / g_0000000141E27028;
}
