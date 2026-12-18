#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034EAE0
void UNITS_SetDynamicPath(D2UnitStrc* pUnit, D2DynamicPathStrc* pPath)
{
#line 387 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    pUnit->pDynamicPath = pPath;
}
