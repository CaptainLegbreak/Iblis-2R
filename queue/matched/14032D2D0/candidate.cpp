// Points two units at each other: each one's data records the other's position and the corner of the other's room.
#include "D2Assert.h"
#include <cstring>

struct D2DynamicPathStrc { unsigned short wOffsetX, wPosX, wOffsetY, wPosY; };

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

struct UnitData_14032D2D0
{
    char unk0x00[0x24];
    int nRoomX;                                        // +0x24
    int nRoomY;                                        // +0x28
    int nTargetX;                                      // +0x2C
    int nTargetY;                                      // +0x30
};

struct D2UnitStrc
{
    int dwUnitType;                                    // +0x00
    unsigned char pad0004[0x10 - 0x04];
    UnitData_14032D2D0* pUnitData;                     // +0x10
    unsigned char pad0018[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;               // +0x38
        D2StaticPathStrc* pStaticPath;                 // +0x38
    };
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;                                     // +0x00
    int nSubtileY;                                     // +0x04
    int nSubtileWidth;                                 // +0x08
    int nSubtileHeight;                                // +0x0C
    int nTileX;                                        // +0x10
    int nTileY;                                        // +0x14
    int nTileWidth;                                    // +0x18
    int nTileHeight;                                   // +0x1C
};

struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2DrlgCoordsStrc tCoords;                          // +0x80
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

static inline void DUNGEON_GetRoomCoordinates(const D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
        memset(pCoords, 0, sizeof(*pCoords));
    else
        memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}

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

// 0x000000014032D2D0
void sub_000000014032D2D0(D2UnitStrc* pUnit, D2UnitStrc* pOther)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pOther);

    pUnit->pUnitData->nTargetX = UNITS_GetXPosition(pOther);
    pUnit->pUnitData->nTargetY = UNITS_GetYPosition(pOther);
    pOther->pUnitData->nTargetX = UNITS_GetXPosition(pUnit);
    pOther->pUnitData->nTargetY = UNITS_GetYPosition(pUnit);

    D2DrlgCoordsStrc tCoords;
    if (D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pOther))
    {
        DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
        pUnit->pUnitData->nRoomX = tCoords.nTileX;
        pUnit->pUnitData->nRoomY = tCoords.nTileY;
    }
    if (D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit))
    {
        DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
        pOther->pUnitData->nRoomX = tCoords.nTileX;
        pOther->pUnitData->nRoomY = tCoords.nTileY;
    }
}
