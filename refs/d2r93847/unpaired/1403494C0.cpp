#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x00000001403494C0
int UNITS_GetFrameCount(const D2UnitStrc* pUnit)
{
#line 1418 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    return pUnit->dwFrameCountPrecise >> 8;
}

