#include "D2Assert.h"
#include "D2R/Structs.h"

void PATH_SetTargetUnit(D2DynamicPathStrc* pPath, D2UnitStrc* pTarget); // 0x0000000140342920

// 0x000000014034E0C0
void UNITS_SetTargetUnit(D2UnitStrc* pUnit, D2UnitStrc* pTarget)
{
#line 2203 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
#line 2205 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3);
#line 375 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->dwUnitType != 5);
    PATH_SetTargetUnit(pUnit->pDynamicPath, pTarget);
}
