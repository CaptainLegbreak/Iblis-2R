#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char padding[4];
    int dwClassId;
};

// 0x0000000140349860
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int)
{
#line 306 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->dwClassId;
    return -1;
}

