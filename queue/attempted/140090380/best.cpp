#include "D2Assert.h"

struct Size_140090380
{
    int nWidth;    // 0x00
    int nHeight;   // 0x04
};

extern int g_000000014190A1C4;   // 0x000000014190A1C4
extern int g_000000014189D3E0;   // 0x000000014189D3E0
Size_140090380 sub_0000000140060AD0();   // 0x0000000140060AD0

inline Size_140090380 GetBaseSize_140090380(int nMode)
{
    Size_140090380 tSize;
    switch (nMode)
    {
    case -1:
        D2_ASSERT(false);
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
    }
    return tSize;
}

inline int ScaleHeight_140090380(Size_140090380 tBase, Size_140090380 tSize)
{
    return g_000000014189D3E0 / 4 * tSize.nHeight / tBase.nHeight;
}

// Scales a quarter of 0x14189D3E0 from the base resolution of the current mode (0: 640x480, 1: 800x600) to the
// height that 0x140060AD0 reports; any other mode asserts.
// 0x0000000140090380
int sub_0000000140090380()
{
    return ScaleHeight_140090380(GetBaseSize_140090380(g_000000014190A1C4), sub_0000000140060AD0());
}
