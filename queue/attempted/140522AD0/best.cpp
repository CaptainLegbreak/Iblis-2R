#include "D2Assert.h"
extern "C" float __cdecl roundf(float fValue);
struct Settings_140544FD0;
Settings_140544FD0* sub_0000000140544FD0();   // 0x0000000140544FD0
float sub_00000001405F9FB0();   // 0x00000001405F9FB0
extern int g_00000001419F525C;   // 0x00000001419F525C

struct Point_140522AD0 { int nX, nY; };
struct Size_140522AD0 { int nWidth, nHeight; };
inline void* operator new(unsigned long long, void* p) noexcept { return p; }

// The screen size of the current resolution mode (0: 640x480, 1: 800x600).
inline Size_140522AD0 GetScreenSize_140522AD0()
{
    Size_140522AD0 tSize = {};
    switch (g_00000001419F525C)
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
// 0x0000000140522AD0
Point_140522AD0 sub_0000000140522AD0(Point_140522AD0 tPoint, float fScale)
// iblis: differs the point and the result are the packed screen coordinates (rcx in, rax out); the caller's declaration passes its view
{
    Size_140522AD0 tSize = GetScreenSize_140522AD0();
    float fCenterX = (float)tSize.nWidth * 0.5f;
    sub_0000000140544FD0();
    float fCenterY = (float)tSize.nHeight * 0.5f - sub_00000001405F9FB0();
    Point_140522AD0 tResult;
    tResult.nY = (int)roundf(((float)tPoint.nY - fCenterY) * fScale + fCenterY);
    tResult.nX = (int)roundf(((float)tPoint.nX - fCenterX) * fScale + fCenterX);
    return tResult;
}
