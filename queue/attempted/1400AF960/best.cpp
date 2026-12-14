// 0x00000001400AF960: the screen size for the current resolution mode (0: 640x480, 1: 800x600); any other mode halts.
#include "D2Assert.h"

extern int g_00000001419F525C;   // 0x00000001419F525C

struct Size_1400AF960
{
    int nWidth;
    int nHeight;
};

struct Mode_1400AF960
{
    int nWidth;
    int nHeight;

    Mode_1400AF960() : nWidth(0), nHeight(0) {}
};

// 0x00000001400AF960
Size_1400AF960 sub_00000001400AF960()
{
    Mode_1400AF960 tSize;
    switch (g_00000001419F525C)
    {
    case -1:
        D2_ASSERT(false);
        break;
    case 0:
        tSize.nWidth = 640;
        tSize.nHeight = 480;
        break;
    case 1:
        tSize.nWidth = 800;
        tSize.nHeight = 600;
        break;
    default:
        D2_ASSERT(false);
        break;
    }
    Size_1400AF960 tResult;
    tResult.nWidth = tSize.nWidth;
    tResult.nHeight = tSize.nHeight;
    return tResult;
}
