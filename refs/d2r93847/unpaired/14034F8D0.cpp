#include "D2Assert.h"
struct D2UnitStrc { unsigned char pad0000[0x124]; unsigned int dwFlags; };
// 0x000000014034F8D0
int UNITS_GetUnitFlag00200000(const D2UnitStrc* pUnit)
{
#line 63 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return (pUnit->dwFlags >> 21) & 1;
    return 0;
}
