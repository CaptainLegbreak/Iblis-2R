#include "D2Assert.h"
#include "D2R/Structs.h"

int PATH_GetXPosition(const D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(const D2DynamicPathStrc* pPath); // 0x0000000140341A30
int PATH_GetDirectionBetweenPoints(int nFromX, int nFromY, int nToX, int nToY); // 0x0000000140380B50

// 0x0000000140349B70
int UNITS_GetDirectionToPoint(const D2UnitStrc* pUnit, int nToX, int nToY)
{
#line 1706 "D2Common\\include\\D2Common\\CmnAccess.h"
    D2_ASSERT(pUnit);
    int nFromX;
    int nFromY;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nFromX = pUnit->pStaticPath->nX;
        break;
    default:
        nFromX = pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
        break;
    }
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        nFromY = pUnit->pStaticPath->nY;
        break;
    default:
        nFromY = pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
        break;
    }
    return PATH_GetDirectionBetweenPoints(nFromX, nFromY, nToX, nToY);
}
