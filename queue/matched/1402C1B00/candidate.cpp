#include "D2Assert.h"

struct Unit_1402C1B00
{
    char pad0[0x4E0];
    unsigned int dwFlags;   // 0x510
};

// 0x00000001402C1B00
void sub_00000001402C1B00(Unit_1402C1B00* pUnit, Unit_1402C1B00** ppResult)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlags & 0x20)
        *ppResult = pUnit;
}
