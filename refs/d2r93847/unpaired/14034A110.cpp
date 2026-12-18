#include "D2Assert.h"

struct D2DynamicPathStrc;

enum D2C_UnitTypes
{
    UNIT_PLAYER = 0,
    UNIT_MONSTER = 1,
    UNIT_OBJECT = 2,
    UNIT_MISSILE = 3,
    UNIT_ITEM = 4,
    UNIT_TILE = 5,
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

struct D2StaticPathStrc
{
    void* pRoom;                                       // +0x00
    int nTargetX;                                      // +0x08
    int nTargetY;                                      // +0x0C
    D2CoordStrc tGameCoords;                           // +0x10
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x38 - 0x04];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

int PATH_GetXPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* hPath);   // 0x0000000140341A30



static __forceinline void GetLocalCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord)
{
#line 1951 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
#line 1952 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pCoord);

    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        *pCoord = pUnit->pStaticPath->tGameCoords;
        break;

    default:
        if (pUnit->pDynamicPath)
        {
            pCoord->nX = PATH_GetXPosition(pUnit->pDynamicPath);
            pCoord->nY = PATH_GetYPosition(pUnit->pDynamicPath);
        }
        else
        {
            pCoord->nX = 0;
            pCoord->nY = 0;
        }
        break;
    }
}

struct D2PathPointStrc { unsigned short nX, nY; };
// 0x000000014034A110
D2PathPointStrc sub_000000014034A110(D2UnitStrc* pUnit)
{
    D2CoordStrc tCoords;
    GetLocalCoords(pUnit, &tCoords);
    D2PathPointStrc tPacked;
    tPacked.nX = static_cast<unsigned short>(tCoords.nX);
    tPacked.nY = static_cast<unsigned short>(tCoords.nY);
    return tPacked;
}
