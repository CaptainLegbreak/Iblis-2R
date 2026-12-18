#include "D2Assert.h"
struct D2UnitStrc { unsigned char pad0000[0x124]; unsigned int dwFlags; };
// 0x000000014034E500
void UNITS_SetInitSeedFlag(D2UnitStrc* pUnit, int bSet)
{
#line 114 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlags = pUnit->dwFlags;
        if (bSet)
           pUnit->dwFlags = dwFlags | 0x10;
        else
           pUnit->dwFlags = dwFlags & ~0x10u;
    }
}
