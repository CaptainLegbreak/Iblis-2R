#include "D2Assert.h"

struct Size_1400A09E0
{
    int nWidth;    // 0x00
    int nHeight;   // 0x04
};

extern int g_00000001419F525C;   // 0x00000001419F525C
extern int g_000000014198C3C0;   // 0x000000014198C3C0
Size_1400A09E0 sub_00000001400659D0();   // 0x00000001400659D0

inline Size_1400A09E0 GetBaseSize_1400A09E0(int nMode)
{
    Size_1400A09E0 tSize;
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

inline int ScaleHeight_1400A09E0(Size_1400A09E0 tBase, Size_1400A09E0 tSize)
{
    return g_000000014198C3C0 / 4 * tSize.nHeight / tBase.nHeight;
}

// Scales a quarter of 0x14198C3C0 from the base resolution of the current mode (0: 640x480, 1: 800x600) to the
// height that 0x1400659D0 reports; any other mode asserts.
// 0x00000001400A09E0
int sub_00000001400A09E0()
{
    return ScaleHeight_1400A09E0(GetBaseSize_1400A09E0(g_00000001419F525C), sub_00000001400659D0());
}
