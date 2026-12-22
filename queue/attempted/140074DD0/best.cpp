#include "D2Assert.h"

struct D2DynamicPathStrc { unsigned short wOffsetX,wPosX,wOffsetY,wPosY; };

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

inline int PATH_GetXPosition(D2DynamicPathStrc* hPath) {return hPath->wPosX;}
inline int PATH_GetYPosition(D2DynamicPathStrc* hPath) {return hPath->wPosY;}

static __forceinline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetXPosition(pUnit->pDynamicPath);
        return 0;
    }
}

static __forceinline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return PATH_GetYPosition(pUnit->pDynamicPath);
        return 0;
    }
}

struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct TileRect_140074DD0
{
    char aUnknown00[0x30];
    int nLeft;                  // 0x30
    int nTop;                   // 0x34
    int nWidth;                 // 0x38
    int nHeight;                // 0x3C
};
TileRect_140074DD0* sub_000000014023C3D0(D2ActiveRoomStrc* pRoom, D2UnitStrc* pUnit);   // 0x000000014023C3D0

// True when the screen point lies inside the tile unit's rectangle, placed at its isometric screen position.
// 0x0000000140074DD0
int sub_0000000140074DD0(D2UnitStrc* pUnit, int nX, int nY)
{
    D2_ASSERT(pUnit->dwUnitType == UNIT_TILE);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    TileRect_140074DD0* pRect = sub_000000014023C3D0(pRoom, pUnit);
    if (!pRect)
        return 0;
    int nUnitX = UNITS_GetXPosition(pUnit);
    int nUnitY = UNITS_GetYPosition(pUnit);
    int nLeft = (nUnitX - nUnitY) * 16 + pRect->nLeft;
    if (nX < nLeft)
        return 0;
    int nTop = pRect->nTop + (nUnitY + nUnitX) * 8;
    if (nY < nTop)
        return 0;
    if (nX > pRect->nWidth + nLeft)
        return 0;
    if (nY > pRect->nHeight + nTop)
        return 0;
    return 1;
}
