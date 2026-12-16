#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char unk0x00[0x08];
    D2CoordStrc tCoords;                    // 0x08
};

struct D2DynamicPathStrc
{
    char unk0x00[0x08];
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x38 - 0x04];
    union
    {
        D2StaticPathStrc* pStaticPath;      // 0x38
        D2DynamicPathStrc* pDynamicPath;    // 0x38
    };
};

// Writes the unit's path coordinates (static path for objects, items and tiles; the dynamic path's otherwise).
// 0x000000014027E820
void sub_000000014027E820(D2UnitStrc* pUnit, D2CoordStrc* pCoords)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pCoords);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        *pCoords = pUnit->pStaticPath->tCoords;
        break;
    default:
        pCoords->nX = pUnit->pDynamicPath->nTargetX;
        pCoords->nY = pUnit->pDynamicPath->nTargetY;
        break;
    }
}
