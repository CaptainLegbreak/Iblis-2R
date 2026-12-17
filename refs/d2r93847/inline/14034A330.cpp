#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char padding[8];
    int dwUnitId;
};

// 0x000000014034A330
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int)
{
#line 275 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->dwUnitId;
    return -1;
}

