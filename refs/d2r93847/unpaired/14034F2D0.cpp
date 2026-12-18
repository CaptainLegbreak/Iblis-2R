#include "D2Assert.h"
#include "D2R/Structs.h"

void PATH_SetTargetPoint(D2DynamicPathStrc* pPath, int nTargetX, int nTargetY); // 0x0000000140342A50

// 0x000000014034F2D0
void UNITS_SetPathTargetPoint(D2UnitStrc* pUnit, int nTargetX, int nTargetY)
{
#line 374 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    PATH_SetTargetPoint(pUnit->pDynamicPath, nTargetX, nTargetY);
}
