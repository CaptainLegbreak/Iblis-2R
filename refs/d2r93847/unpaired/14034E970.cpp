#include "D2Assert.h"
struct D2ObjectDataStrc { unsigned char pad0000[0x18]; int nOperatorGUID; };
struct D2UnitStrc { int dwUnitType; unsigned char pad0004[12]; D2ObjectDataStrc* pObjectData; };
// 0x000000014034E970
void UNITS_SetObjectOperatorGUID(D2UnitStrc* pUnit, int nOperatorGUID)
{
#line 964 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
#line 965 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType == 2);
    pUnit->pObjectData->nOperatorGUID = nOperatorGUID;
}
