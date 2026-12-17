#include "D2Assert.h"

struct D2UnitStrc
{
    int dwUnitType;
};

// 0x000000014034B9D0
int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
#line 223 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
    {
        return pUnit->dwUnitType;
    }
    return 6;
}

