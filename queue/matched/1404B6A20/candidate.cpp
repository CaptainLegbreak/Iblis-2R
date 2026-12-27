#include "D2Assert.h"

struct Point_1404B6A20
{
    int x;                                  // 0x0
    int y;                                  // 0x4
};

struct Vector2_1404B6A20
{
    float x;                                // 0x0
    float y;                                // 0x4
};

extern int g_000000014190A1C4;   // 0x000000014190A1C4

// The size of the classic screen in the given mode.
inline Point_1404B6A20 GetModeSize_1404B6A20(int nMode)
{
    Point_1404B6A20 tSize = {};
    switch (nMode)
    {
    case 0:
        tSize.x = 640;
        tSize.y = 480;
        break;
    case 1:
        tSize.x = 800;
        tSize.y = 600;
        break;
    case -1:
    default:
        D2_ASSERT(false);
    }
    return tSize;
}

inline void GetSize(int* pWidth, int* pHeight)
{
    const Point_1404B6A20 tSize = GetModeSize_1404B6A20(g_000000014190A1C4);
    if (pWidth)
        *pWidth = tSize.x;
    if (pHeight)
        *pHeight = tSize.y;
}

// The size of the classic screen in the current mode, as floats.
// 0x00000001404B6A20
Vector2_1404B6A20 sub_00000001404B6A20()
{
    int nWidth, nHeight;
    GetSize(&nWidth, &nHeight);
    return { (float)nWidth, (float)nHeight };
}
