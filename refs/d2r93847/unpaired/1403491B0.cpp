#include "D2Assert.h"
#include "D2R/Structs.h"

void PATH_FacePoint(D2DynamicPathStrc* pPath, int nX, int nY, int bImmediate); // 0x00000001403416C0

// 0x00000001403491B0
void UNITS_FacePoint(D2UnitStrc* pUnit, int nX, int nY)
{
#line 374 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    D2DynamicPathStrc* pPath = pUnit->pDynamicPath;
    if (!pPath)
    {
#line 4346 "D2Common\\src\\Units\\Units.cpp"
        D2_ASSERT(pPath);
        return;
    }

    PATH_FacePoint(pPath, nX, nY, 0);
}
