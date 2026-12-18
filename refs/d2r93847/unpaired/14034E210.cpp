#include "D2Assert.h"
#include "D2R/Structs.h"

// 0x000000014034E210
void UNITS_SetStaticPathX(D2UnitStrc* pUnit, int nX)
{
#line 1676 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pUnit->pStaticPath->nX = nX;
        break;
    default:
#line 1689 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(false);
        break;
    }
}
