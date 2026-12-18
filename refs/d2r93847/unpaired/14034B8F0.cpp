#include "D2Assert.h"
#include "D2R/Structs.h"

int PATH_GetTargetX(const D2DynamicPathStrc* pPath); // 0x0000000140341CC0

// 0x000000014034B8F0
int UNITS_GetPathTargetX(const D2UnitStrc* pUnit)
{
#line 374 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return PATH_GetTargetX(pUnit->pDynamicPath);
}
