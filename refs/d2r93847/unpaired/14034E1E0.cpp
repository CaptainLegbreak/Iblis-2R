#include "D2Assert.h"

struct D2UnitStrc
{
    unsigned char padding[0x1BD];
    unsigned char nDataSet;
};

// 0x000000014034E1E0
void UNITS_SetDataSet(D2UnitStrc* pUnit, unsigned char nDataSet)
{
#line 101 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        pUnit->nDataSet = nDataSet;
}
