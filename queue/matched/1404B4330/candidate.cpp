extern "C" float atanf(float);

struct Camera_14058B180
{
    char aPad000[0x12C];
    float fValue;   // 0x12C
};

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40

struct View_00000001404B4330;
void sub_00000001404B4200(View_00000001404B4330* pView, float fScale);   // 0x00000001404B4200

// Applies the camera value scaled by the view's field of view in degrees (2 * atan(0.03)).
// 0x00000001404B4330
void sub_00000001404B4330(View_00000001404B4330* pView)
{
    sub_00000001407EA880();
    float fHalfAngle = atanf(0.03f);
    Camera_14058B180* pCamera = sub_0000000140801D40();
    float fDegrees = (fHalfAngle + fHalfAngle) * 180.0f / 3.14159274f;
    sub_00000001404B4200(pView, pCamera->fValue / fDegrees);
}
