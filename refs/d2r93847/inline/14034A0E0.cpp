#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char padding[0x1BD];
    unsigned char nDataSet;
};

// 0x000000014034A0E0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
#line 88 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        return pUnit->nDataSet;
    return 0;
}
