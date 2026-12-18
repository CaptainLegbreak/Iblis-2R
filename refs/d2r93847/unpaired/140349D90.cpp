#include "D2Assert.h"
#include "D2R/Structs.h"

int PATH_GetPrecisionX(const D2DynamicPathStrc* pPath); // 0x00000001402EF880

// 0x0000000140349D90
int UNITS_GetPrecisionX(const D2UnitStrc* pUnit)
{
#line 1629 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return static_cast<int>(static_cast<unsigned int>(pUnit->pStaticPath->nX) << 16);
    default:
        return PATH_GetPrecisionX(pUnit->pDynamicPath);
    }
}
