extern "C" float atanf(float);

struct Camera_1405F9FB0
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
Camera_1405F9FB0* sub_0000000140872F80();   // 0x0000000140872F80

struct View_0000000140522C00;
void sub_0000000140522AD0(View_0000000140522C00* pView, float fScale);   // 0x0000000140522AD0

// Applies the camera value scaled by the view's field of view in degrees (2 * atan(0.03)).
// 0x0000000140522C00
void sub_0000000140522C00(View_0000000140522C00* pView)
{
    sub_000000014085BA30();
    float fHalfAngle = atanf(0.03f);
    Camera_1405F9FB0* pCamera = sub_0000000140872F80();
    float fDegrees = (fHalfAngle + fHalfAngle) * 180.0f / 3.14159274f;
    sub_0000000140522AD0(pView, pCamera->fValue / fDegrees);
}
