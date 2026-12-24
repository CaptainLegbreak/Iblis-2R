// 0x000000014009EB50: the screen size for the current resolution mode (0: 640x480, 1: 800x600); any other mode halts.
#include "D2Assert.h"

extern int g_000000014190A1C4;   // 0x000000014190A1C4

struct Size_14009EB50
{
    int nWidth;
    int nHeight;
};

struct Mode_14009EB50
{
    int nWidth;
    int nHeight;

    Mode_14009EB50() : nWidth(0), nHeight(0) {}
};

// 0x000000014009EB50
Size_14009EB50 sub_000000014009EB50()
{
    Mode_14009EB50 tSize;
    switch (g_000000014190A1C4)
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
    Size_14009EB50 tResult;
    tResult.nWidth = tSize.nWidth;
    tResult.nHeight = tSize.nHeight;
    return tResult;
}
