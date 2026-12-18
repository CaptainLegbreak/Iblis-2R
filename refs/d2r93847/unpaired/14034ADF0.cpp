#include "D2Assert.h"
struct D2ObjectDataStrc { unsigned char pad0000[9]; unsigned char nObjectData09; };
struct D2UnitStrc { int dwUnitType; unsigned char pad0004[12]; D2ObjectDataStrc* pObjectData; };
// 0x000000014034ADF0
unsigned char UNITS_GetObjectData09(const D2UnitStrc* pUnit)
{
#line 4712 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
#line 4713 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType == 2);
    return pUnit->pObjectData->nObjectData09;
}
