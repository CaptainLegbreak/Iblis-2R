// Takes a unit out of the walkable world for removal: clears its state flags, lifts its two collision bits
// (0x1000 and 0x100) at its position, stops its path, removes the units linked to it that are objects, and queues
// the removal event for 12 frames on.
#include "D2Assert.h"

struct Game_140335020;
struct Unit_140335020
{
    unsigned short wUnknown00;                  // 0x00
    unsigned short wFlags;                      // 0x02
    int nUnitId;                                // 0x04
    char aUnknown08[0x30];
    Unit_140335020* pRoomNext;                  // 0x38
};
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020

struct Game;
struct Unit;
void EVENT_SetEvent(Game* game, Unit* unit, int type, unsigned int frame, int param, int extra, int flags);   // 0x0000000140336780

struct D2ActiveRoomStrc;
struct CollisionGrid_1402AB0A0
{
    int nSubtileX;                  // 0x00
    int nSubtileY;                  // 0x04
    int nWidth;                     // 0x08
    char _unk0x0C[0x14];
    unsigned short* pMask;          // 0x20
};

struct Room_1402AB0A0
{
    char _unk0x00[0x38];
    CollisionGrid_1402AB0A0* pCollisionGrid;   // 0x38
};
Room_1402AB0A0* COLLISION_GetRoomBySubTileCoordinates(Room_1402AB0A0* pRoom, int nX, int nY);   // 0x000000014029DA80

struct D2StaticPathStrc
{
    char pad00[0x10];
    int dwPosX;                     // 0x10
    int dwPosY;                     // 0x14
};

struct D2DynamicPathStrc
{
    unsigned short wOffsetX;        // 0x00
    unsigned short wPosX;           // 0x02
    unsigned short wOffsetY;        // 0x04
    unsigned short wPosY;           // 0x06
    char pad08[0x54];
    int nMode;                      // 0x5C
    char pad60[0x04];
    int nVelocity;                  // 0x64
};

struct D2UnitStrc
{
    int dwUnitType;                 // 0x000
    char pad004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;   // 0x038
        D2StaticPathStrc* pStaticPath;
    };
    char pad040[0xE4];
    unsigned int dwFlagEx;          // 0x124
    char pad128[0x20];
    Unit_140335020* pLinkedUnits;   // 0x148
};
Room_1402AB0A0* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct D2GameStrc
{
    char pad000[0x170];
    unsigned int frame;             // 0x170
};

static inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

static inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->dwPosY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

static inline void ClearCollisionMask(Room_1402AB0A0* pRoom, int nX, int nY, unsigned short nKeep)
{
    Room_1402AB0A0* pFound = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pFound)
    {
        CollisionGrid_1402AB0A0* pGrid = pFound->pCollisionGrid;
        if (pGrid && pGrid->pMask)
        {
            *(pGrid->pMask + (nY - pGrid->nSubtileY) * pGrid->nWidth + (nX - pGrid->nSubtileX)) &= nKeep;
        }
    }
}

// 0x000000014049A5E0
void sub_000000014049A5E0(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (pUnit)
        pUnit->dwFlagEx &= ~0xEu;

    ClearCollisionMask(UNITS_GetRoom(pUnit), UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0xEFFF);
    ClearCollisionMask(UNITS_GetRoom(pUnit), UNITS_GetXPosition(pUnit), UNITS_GetYPosition(pUnit), 0xFEFF);

    D2_ASSERT(pUnit->dwUnitType != 5);
    pUnit->pDynamicPath->nMode = 5;
    D2_ASSERT(pUnit->dwUnitType != 5);
    pUnit->pDynamicPath->nVelocity = 0;

    Unit_140335020* pLinked = pUnit->pLinkedUnits;
    while (pLinked)
    {
        Unit_140335020* pNext = pLinked->pRoomNext;
        if ((unsigned char)pLinked->wUnknown00 == 2)
            sub_0000000140335020(reinterpret_cast<Game_140335020*>(pGame), pLinked);
        pLinked = pNext;
    }

    EVENT_SetEvent(reinterpret_cast<Game*>(pGame), reinterpret_cast<Unit*>(pUnit), 2, pGame->frame + 12, 0, 0, 0);
}
