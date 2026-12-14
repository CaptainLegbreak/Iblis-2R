#include "D2Assert.h"

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2PathPointStrc
{
    unsigned short nX;                      // 0x00
    unsigned short nY;                      // 0x02
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    D2CoordStrc tCoords;                    // 0x10
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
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

// Returns the unit's position as a 16-bit point (static path for objects, items and tiles; the dynamic path's otherwise).
// 0x000000014027E790
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2CoordStrc tCoords;
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        tCoords.nX = pUnit->pStaticPath->tCoords.nX;
        tCoords.nY = pUnit->pStaticPath->tCoords.nY;
        break;
    default:
        if (pUnit->pDynamicPath)
        {
            tCoords.nX = pUnit->pDynamicPath->wPosX;
            tCoords.nY = pUnit->pDynamicPath->wPosY;
        }
        else
        {
            tCoords.nX = 0;
            tCoords.nY = 0;
        }
        break;
    }
    D2PathPointStrc tPoint;
    tPoint.nX = (unsigned short)tCoords.nX;
    tPoint.nY = (unsigned short)tCoords.nY;
    return tPoint;
}
