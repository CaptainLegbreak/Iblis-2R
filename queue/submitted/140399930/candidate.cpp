// Per-frame step of the missiles that lie in the room: marks the missile's sub-tile, then runs the common step.
#include "D2Assert.h"
struct D2GameStrc;

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
    char _unk0x08[0x98];
    int bCollisionValid;                      // 0xA0
};

struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

struct D2RoomCollisionGridStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    char _unk0x10[0x10];
    unsigned short* pCollisionMask;         // 0x20
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x38];
    D2RoomCollisionGridStrc* pCollisionGrid;    // 0x38
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit); // 0x0000000140237CA0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY); // 0x0000000140255D60
int sub_0000000140399200(D2GameStrc* pGame, D2UnitStrc* pMissile); // 0x0000000140399200

static inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

static inline int UNITS_GetClientX(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
    }
}

static inline int UNITS_GetClientY(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
    }
}

static inline void COLLISION_SetCellMask(D2RoomCollisionGridStrc* pGrid, int nX, int nY, int nMask)
{
    if (!pGrid || !pGrid->pCollisionMask)
        return;
    pGrid->pCollisionMask[(long long)((nY - pGrid->nY) * pGrid->nWidth) + (nX - pGrid->nX)] |= nMask;
}

static inline void COLLISION_SetMask(D2ActiveRoomStrc* pRoom, int nX, int nY, int nMask)
{
    D2ActiveRoomStrc* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pFound)
        COLLISION_SetCellMask(pFound->pCollisionGrid, nX, nY, nMask);
}

// 0x0000000140399930
int sub_0000000140399930(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    const D2DynamicPathStrc* pPath = UNITS_GetDynamicPath(pMissile);
    if (pPath && pPath->bCollisionValid)
        return sub_0000000140399200(pGame, pMissile);
    const int nY = UNITS_GetClientY(pMissile);
    const int nX = UNITS_GetClientX(pMissile);
    COLLISION_SetMask(UNITS_GetRoom(pMissile), nX, nY, 0x40);
    return sub_0000000140399200(pGame, pMissile);
}
