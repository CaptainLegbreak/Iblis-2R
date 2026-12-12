#include "D2Assert.h"

struct Unit_14030A6D0
{
    char pad0[0x510];
    unsigned int dwFlags;   // 0x510
};

// 0x000000014030A6D0
void sub_000000014030A6D0(Unit_14030A6D0* pUnit, Unit_14030A6D0** ppResult)
{
    D2_ASSERT(pUnit);
    if (pUnit->dwFlags & 0x20)
        *ppResult = pUnit;
}
