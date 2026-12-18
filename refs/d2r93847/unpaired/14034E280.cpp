#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034E280
void UNITS_SetStaticPathY(D2UnitStrc* pUnit, int nY)
{
#line 1700 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->nY = nY;
        break;
    default:
#line 1713 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(false);
        break;
    }
}
