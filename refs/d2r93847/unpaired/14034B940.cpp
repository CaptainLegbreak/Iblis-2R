#include "D2Assert.h"
#include "D2R/Structs.h"

int PATH_GetTargetY(const D2DynamicPathStrc* pPath); // 0x0000000140341CD0

// 0x000000014034B940
int UNITS_GetPathTargetY(const D2UnitStrc* pUnit)
{
#line 374 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return PATH_GetTargetY(pUnit->pDynamicPath);
}
