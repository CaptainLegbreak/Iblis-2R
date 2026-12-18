#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034DE10
void UNITS_SetUnitClassId(D2UnitStrc* pUnit, int nClassId)
{
#line 317 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (pUnit)
        pUnit->dwClassId = nClassId;
}
