// Tells whether a dead monster of the given class lies at these subtile coordinates, among active or inactive units.
#include "D2Assert.h"

struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[4];
    int dwAnimMode;                         // 0x00C
    char unk0x010[0x114];
    unsigned int dwFlags;                   // 0x124
    unsigned int dwFlagEx;                  // 0x128
    char unk0x12C[0x34];
    D2UnitStrc* pRoomNext;                  // 0x160
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x18
    char unk0x20[0x60];
    int nSubtileX;                          // 0x80
    int nSubtileY;                          // 0x84
    int nSubtileWidth;                      // 0x88
    int nSubtileHeight;                     // 0x8C
    char unk0x90[0x18];
    D2UnitStrc* pUnitFirst;                 // 0xA8
    D2ActiveRoomStrc* pRoomNext;            // 0xB0
};
struct D2DrlgActStrc
{
    char unk0x00[0x18];
    D2ActiveRoomStrc* pRoom;                // 0x18
};
struct D2InactiveMonsterNodeStrc
{
    char unk0x00[8];
    int nClassId;                           // 0x08
    char unk0x0C[0xC];
    unsigned char nFlags;                   // 0x18
    char unk0x19[0x97];
    D2InactiveMonsterNodeStrc* pNext;       // 0xB0
};
struct D2InactiveUnitListStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    void* pInactiveItems;                   // 0x08
    D2InactiveMonsterNodeStrc* pInactiveMonsters; // 0x10
    void* pInactiveUnits;                   // 0x18
    D2InactiveUnitListStrc* pNext;          // 0x20
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x89];
    D2DrlgActStrc** ppAct;                  // 0x190
    char unk0x198[0x18];
    D2InactiveUnitListStrc** pInactiveUnitList; // 0x1B0
};

D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
unsigned char DATATBLS_GetActFromLevel(unsigned char nVersion, int nLevelId);   // 0x00000001402593D0

inline bool DungeonTestRoomGame(const D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    return nX >= pRoom->nSubtileX && nX < pRoom->nSubtileX + pRoom->nSubtileWidth && nY >= pRoom->nSubtileY && nY < pRoom->nSubtileY + pRoom->nSubtileHeight;
}

inline int SUNIT_IsDead(D2UnitStrc* pUnit)
{
    if (!pUnit || (pUnit->dwFlags & 0x10000))
        return 1;

    switch (pUnit->dwUnitType)
    {
    case 0:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 17)
            return 1;
        break;
    case 1:
        if (pUnit->dwAnimMode == 0 || pUnit->dwAnimMode == 12)
            return 1;
        break;
    default:
        if (pUnit->dwFlagEx & 0x4000000)
            return 1;
        break;
    }
    return 0;
}

inline D2InactiveUnitListStrc* SUNITINACTIVE_GetListNodeFromCoordinates(D2GameStrc* pGame, unsigned char nAct, int nX, int nY)
{
    D2InactiveUnitListStrc* pList = pGame->pInactiveUnitList[nAct];
    int bFound = 0;
    for (; pList; pList = pList->pNext)
    {
        if (nX == pList->nX && nY == pList->nY)
        {
            bFound = 1;
            break;
        }
        if (nX > pList->nX)
            break;
    }
    return bFound ? pList : nullptr;
}

// 0x000000014037DAF0
int sub_000000014037DAF0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, short nClassId)
{
    D2_ASSERT(pGame);
    D2_ASSERT(pRoom);
    D2_ASSERT(nX && nY);

    D2ActiveRoomStrc* pTargetRoom = COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY);
    const int nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, pRoom->pDrlgRoom->pLevel->nLevelId);

    if (!pTargetRoom)
    {
        if (pGame->ppAct[nAct])
        {
            for (pTargetRoom = pGame->ppAct[nAct]->pRoom; pTargetRoom; pTargetRoom = pTargetRoom->pRoomNext)
            {
                if (DungeonTestRoomGame(pTargetRoom, nX, nY))
                    break;
            }
        }
    }

    if (pTargetRoom)
    {
        for (D2UnitStrc* pUnit = pTargetRoom->pUnitFirst; pUnit; pUnit = pUnit->pRoomNext)
        {
            if (pUnit->dwUnitType == 1 && (short)pUnit->dwClassId == nClassId && SUNIT_IsDead(pUnit))
                return 1;
        }
    }

    D2InactiveUnitListStrc* pList = SUNITINACTIVE_GetListNodeFromCoordinates(pGame, nAct, nX, nY);
    if (!pList)
        return 0;

    for (D2InactiveMonsterNodeStrc* pNode = pList->pInactiveMonsters; pNode; pNode = pNode->pNext)
    {
        if (pNode->nClassId == nClassId && (pNode->nFlags & 4))
            return 1;
    }

    return 0;
}
