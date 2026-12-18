#include "D2Assert.h"
#include "D2R/Structs.h"

int PATH_GetPrecisionY(const D2DynamicPathStrc* pPath); // 0x00000001403419F0

// 0x0000000140349DE0
int UNITS_GetPrecisionY(const D2UnitStrc* pUnit)
{
#line 1653 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return static_cast<int>(static_cast<unsigned int>(pUnit->pStaticPath->nY) << 16);
    default:
        return PATH_GetPrecisionY(pUnit->pDynamicPath);
    }
}
