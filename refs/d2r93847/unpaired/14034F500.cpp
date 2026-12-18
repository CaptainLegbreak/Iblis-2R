#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034F500
int UNITS_GetAnimationLimitFlag(const D2UnitStrc* pUnit)
{
#line 76 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return (pUnit->dwFlags >> 27) & 1;
    return 0;
}
