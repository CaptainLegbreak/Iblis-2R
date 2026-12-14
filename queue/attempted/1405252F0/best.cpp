// Returns the base screen size for the resolution mode at g_00000001419F525C as floats: 640x480 for mode 0 and
// 800x600 for mode 1. Asserts on any other mode, including -1 (not set).
#include "D2Assert.h"

struct Size_1405252F0
{
    int nWidth;     // 0x00
    int nHeight;    // 0x04
};
struct Vector2_1405252F0
{
    float fX;       // 0x00
    float fY;       // 0x04
};

extern int g_00000001419F525C;   // 0x00000001419F525C

inline Vector2_1405252F0 ToVector2_1405252F0(Size_1405252F0 tSize)
{
    Vector2_1405252F0 tResult = { (float)tSize.nWidth, (float)tSize.nHeight };
    return tResult;
}

inline Size_1405252F0 GetBaseSize_1405252F0()
{
    Size_1405252F0 tSize = {};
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

// 0x00000001405252F0
Vector2_1405252F0 sub_00000001405252F0()
{
    return ToVector2_1405252F0(GetBaseSize_1405252F0());
}
