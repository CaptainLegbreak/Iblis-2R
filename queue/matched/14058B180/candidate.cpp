extern "C" float atanf(float);

struct Camera_14058B180
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();      // 0x0000000140801D40

extern float g_0000000141D37DA8;               // 0x0000000141D37DA8

// Converts the camera value at +0x12C into a fraction of the view angle (twice atan 0.03, in degrees).
// 0x000000014058B180
float sub_000000014058B180()
{
    sub_00000001407EA880();
    float fAngle = atanf(0.03f);
    Camera_14058B180* pCamera = sub_0000000140801D40();
    float fDegrees = (fAngle + fAngle) * 180.0f / 3.1415927f;
    return (1.0f - pCamera->fValue / fDegrees) * 10.0f / g_0000000141D37DA8;
}
