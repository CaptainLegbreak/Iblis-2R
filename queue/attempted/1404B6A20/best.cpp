// Returns the base screen size for the resolution mode at g_000000014190A1C4 as floats: 640x480 for mode 0 and
// 800x600 for mode 1. Asserts on any other mode, including -1 (not set).
#include "D2Assert.h"

struct Size_1404B6A20
{
    int nWidth;     // 0x00
    int nHeight;    // 0x04
};
struct Vector2_1404B6A20
{
    float fX;       // 0x00
    float fY;       // 0x04
};

extern int g_000000014190A1C4;   // 0x000000014190A1C4

inline Vector2_1404B6A20 ToVector2_1404B6A20(Size_1404B6A20 tSize)
{
    Vector2_1404B6A20 tResult = { (float)tSize.nWidth, (float)tSize.nHeight };
    return tResult;
}

inline Size_1404B6A20 GetBaseSize_1404B6A20()
{
    Size_1404B6A20 tSize = {};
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

// 0x00000001404B6A20
Vector2_1404B6A20 sub_00000001404B6A20()
{
    return ToVector2_1404B6A20(GetBaseSize_1404B6A20());
}
