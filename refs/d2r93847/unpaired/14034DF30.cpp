#include "D2Assert.h"
struct D2UnitStrc { unsigned char pad0000[0x128]; unsigned int dwFlagsEx; };
// 0x000000014034DF30
void UNITS_SetExtendedFlag00040000(D2UnitStrc* pUnit, int bSet)
{
#line 134 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        unsigned int dwFlagsEx = pUnit->dwFlagsEx;
        if (bSet)
           pUnit->dwFlagsEx = dwFlagsEx | 0x40000;
        else
           pUnit->dwFlagsEx = dwFlagsEx & ~0x40000u;
    }
}
