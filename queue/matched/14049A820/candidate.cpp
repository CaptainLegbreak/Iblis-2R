// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2DynamicPathStrc
{
    char unk0x00[0x2];
    unsigned short wPosX;                   // 0x02
    char unk0x04[0x2];
    unsigned short wPosY;                   // 0x06
    char unk0x08[0x54];
    int nMode;                              // 0x5C
    char unk0x60[0x4];
    int nVelocity;                          // 0x64
};

struct D2UnitStaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct UnitEvent;
struct D2RoomCollisionGridStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
    char unk0x10[0x10];
    unsigned short* pCollisionMask;         // 0x20
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x38];
    D2RoomCollisionGridStrc* pCollisionGrid; // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;
        D2UnitStaticPathStrc* pStaticPath;
    };                                      // 0x038
    char unk0x40[0xE4];
    unsigned int dwFlagEx;                  // 0x124
    char unk0x128[0x20];
    UnitEvent* pLinkedUnits;                // 0x148
};

struct D2GameStrc
{
    char unk0x00[0x170];
    int frame;                              // 0x170
};

struct UnitEvent
{
    unsigned char type;                     // 0x00
    char unk0x01[0x37];
    UnitEvent* next;                        // 0x38
};
void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
int PATH_GetUnitCollisionPattern(D2UnitStrc* pUnit);   // 0x000000014026CF30
int Teleport(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nArg6, int nArg7);   // 0x000000014037A5F0
// iblis: differs the result is used here: it is zero when the unit could not be placed
void sub_00000001402ACB80(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned int nMask);   // 0x00000001402ACB80
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, int nArg5, int nArg6, int nArg7);   // 0x0000000140336780

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    if (pUnit)
    {
        UnitEvent* pNext;
        for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
        {
            pNext = pEvent->next;
            if (pEvent->type == nType)
                sub_0000000140335020(pGame, pEvent);
        }
    }
}

inline void UNITS_SetUnitFlag(D2UnitStrc* pUnit, unsigned int dwFlag)
{
    if (pUnit)
        pUnit->dwFlagEx |= dwFlag;
}

inline D2DynamicPathStrc* UNITS_GetDynamicPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

inline void COLLISION_SetTileMask(D2ActiveRoomStrc* pRoom, int nX, int nY, unsigned short nMask)
{
    D2ActiveRoomStrc* pTileRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    if (pTileRoom)
    {
        D2RoomCollisionGridStrc* pGrid = pTileRoom->pCollisionGrid;
        if (pGrid && pGrid->pCollisionMask)
            *(pGrid->pCollisionMask + (nX - pGrid->nX) + (nY - pGrid->nY) * pGrid->nWidth) |= nMask;
    }
}

inline void AITACTICS_Reschedule(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrames)
{
    EVENT_DeleteEvent(pGame, pUnit, 2);
    EVENT_SetEvent(pGame, pUnit, 2, pGame->frame + (nFrames ? nFrames : 1), 0, 0, 0);
}

// Puts a unit that had no ground collision back on the ground: its target flags, its place in the room and the
// collision tile under it.
// 0x000000014049A820
int AITHINK_TryRestoreGroundCollision(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    UNITS_SetUnitFlag(pUnit, 0x2);
    UNITS_SetUnitFlag(pUnit, 0x4);
    UNITS_SetUnitFlag(pUnit, 0x8);
    if (PATH_GetUnitCollisionPattern(pUnit) == 1)
        return 0;
    const int nY = UNITS_GetYPosition(pUnit);
    const int nX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!Teleport(pGame, pUnit, pRoom, nX, nY, 0, 0))
        return 0;
    const int nNewY = UNITS_GetYPosition(pUnit);
    const int nNewX = UNITS_GetXPosition(pUnit);
    D2ActiveRoomStrc* pNewRoom = UNITS_GetRoom(pUnit);
    sub_00000001402ACB80(pNewRoom, nNewX, nNewY, 0x100);
    COLLISION_SetTileMask(pNewRoom, nNewX, nNewY, 0x1000);
    UNITS_GetDynamicPath(pUnit)->nMode = 1;
    UNITS_GetDynamicPath(pUnit)->nVelocity = 0x3C01;
    AITACTICS_Reschedule(pGame, pUnit, 12);
    return 1;
}
