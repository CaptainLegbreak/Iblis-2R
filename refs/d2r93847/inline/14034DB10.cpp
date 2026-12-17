#include "D2Assert.h"
struct D2UnitStrc { unsigned char pad0000[0x124]; unsigned int dwFlags; };
// 0x000000014034DB10
void UNITS_SetUnitFlag04(D2UnitStrc* pUnit, int bSet)
{
#line 114 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlags = pUnit->dwFlags;
        if (bSet)
           pUnit->dwFlags = dwFlags | 0x04;
        else
           pUnit->dwFlags = dwFlags & ~0x04u;
    }
}
