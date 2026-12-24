#include "D2Assert.h"
extern "C" float __cdecl roundf(float fValue);
struct Settings_1404D6780;
Settings_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
float sub_000000014058B180();   // 0x000000014058B180
extern int g_000000014190A1C4;   // 0x000000014190A1C4

struct Point_1404B4200 { int nX, nY; };
struct Size_1404B4200 { int nWidth, nHeight; };
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

// The screen size of the current resolution mode (0: 640x480, 1: 800x600).
inline Size_1404B4200 GetScreenSize_1404B4200()
{
    Size_1404B4200 tSize = {};
    switch (g_000000014190A1C4)
    {
    case 0:
        tSize.nWidth = 640;
        tSize.nHeight = 480;
        break;
    case 1:
        tSize.nWidth = 800;
        tSize.nHeight = 600;
        break;
    case -1:
    default:
        D2_ASSERT(false);
    }
    return tSize;
}

// Scales a screen point about the screen centre (the vertical centre lowered by the camera's view fraction).
// 0x00000001404B4200
Point_1404B4200 sub_00000001404B4200(Point_1404B4200 tPoint, float fScale)
// iblis: differs the point and the result are the packed screen coordinates (rcx in, rax out); the caller's declaration passes its view
{
    Size_1404B4200 tSize = GetScreenSize_1404B4200();
    float fCenterX = (float)tSize.nWidth * 0.5f;
    sub_00000001404D6780();
    float fCenterY = (float)tSize.nHeight * 0.5f - sub_000000014058B180();
    Point_1404B4200 tResult;
    tResult.nY = (int)roundf(((float)tPoint.nY - fCenterY) * fScale + fCenterY);
    tResult.nX = (int)roundf(((float)tPoint.nX - fCenterX) * fScale + fCenterX);
    return tResult;
}
