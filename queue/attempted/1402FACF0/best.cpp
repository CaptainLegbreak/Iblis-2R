#include "D2Assert.h"
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
// One place an item can be: on the ground, in a grid, on the body or on the cursor.
struct ItemPosition
{
    int nMode;                              // 0x00
    int nPage;                              // 0x04
    D2PathPointStrc tPoint;                 // 0x08
    int nBodyLoc;                           // 0x0C

    // On the cursor (0x140243430).
    ItemPosition()
    {
        nMode = 4;
        nPage = 0xFF;
        tPoint.X = 0;
        tPoint.Y = 0;
        nBodyLoc = 0;
    }
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x40];
    unsigned char nPrevPage;                // 0x5C
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int nFlags;                             // 0x01C
    char unk0x20[0xB10];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char unk0x090[0x98];
    unsigned int secondaryFlags;            // 0x128
    char unk0x12C[0x2C];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nVersion;                 // 0x0106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D7E10(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x00000001402D7E10
// iblis: differs the same object under the type this unit uses
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540


struct D2DataTablesStrc
{
    char unk0x000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk0x000[0x1BD];
    unsigned char b1BD;                     // 0x1BD
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x3C];
    void* pCursorItem;                      // 0x40
};
int sub_00000001402FA760(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId);   // 0x00000001402FA760
int sub_0000000140242B60(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2UnitStrc* pOther, int nBodyLoc, unsigned char nArg5);   // 0x0000000140242B60
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nPage, int bExpansion);   // 0x00000001402385C0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
int sub_000000014023F460(void* pInventory, D2UnitStrc* pItem, int nGrid, int* pX, int* pY, unsigned char nPage);   // 0x000000014023F460
// iblis: differs the same object under the type this unit uses

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (pUnit)
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_1402FACF0
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOtherId;                           // 0x05
    int nOffHandId;                         // 0x09
    unsigned int nBodyLoc;                  // 0x0D
    unsigned int nPoint;                    // 0x11
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline void SetGridPosition(ItemPosition& tPosition, int nPage, D2PathPointStrc tPoint)
{
    tPosition.nMode = 0;
    tPosition.nPage = nPage;
    tPosition.tPoint = tPoint;
    tPosition.nBodyLoc = 0;
}

inline void SetBodyPosition(ItemPosition& tPosition, int nBodyLoc)
{
    tPosition.nMode = 1;
    tPosition.nPage = 0xFF;
    tPosition.tPoint.X = (unsigned short)nBodyLoc;
    tPosition.tPoint.Y = 0;
    tPosition.nBodyLoc = nBodyLoc;
}

struct ItemIdList
{
    int aIds[3];

    ItemIdList()
    {
        aIds[0] = -1;
        aIds[1] = -1;
        aIds[2] = -1;
    }
};

// Client packet: puts a two-handed item in one hand; what was worn in both goes to the cursor and the backpack.
// 0x00000001402FACF0
int sub_00000001402FACF0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1402FACF0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1402FACF0));
    Packet_1402FACF0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    const int nItemId = tPacket.nItemId;
    const int nOtherId = tPacket.nOtherId;
    const int nOffHandId = tPacket.nOffHandId;
    ItemIdList tItemIds;
    tItemIds.aIds[0] = nItemId;
    tItemIds.aIds[1] = nOtherId;
    tItemIds.aIds[2] = nOffHandId;
    const int nBodyLoc = tPacket.nBodyLoc < 11 ? tPacket.nBodyLoc : 0;
    const int nHand = nBodyLoc == 5 ? 5 : 4;
    const int nOtherHand = nBodyLoc == 5 ? 4 : 5;
    ItemPosition aFrom[3];
    SetBodyPosition(aFrom[1], nHand);
    SetBodyPosition(aFrom[2], nOtherHand);
    ItemPosition aTo[3];
    aTo[0] = aFrom[1];
    aTo[1] = aFrom[0];
    SetGridPosition(aTo[2], 0, MakePoint(tPacket.nPoint));

    if (sub_00000001402FA760(pGame, pPlayer, nItemId, nOtherId))
        return 1;
    D2UnitStrc* pOffHand = SUNIT_GetServerUnit(pGame, 4, nOffHandId);
    if (sub_0000000140242B60(pPlayer, SUNIT_GetServerUnit(pGame, 4, nItemId), pOffHand, nHand, 0xFF))
        return 1;

    D2UnitStrc* pMoved = SUNIT_GetServerUnit(pGame, 4, nOffHandId);
    int nX;
    int nY;
    const int nGrid = sub_00000001402385C0(pPlayer, 0, pGame->nVersion != 1);
    if (!sub_000000014023F460(sub_0000000140236970(pPlayer), pMoved, nGrid, &nX, &nY, 0))
        return 1;
    if ((unsigned short)tPacket.nPoint != (unsigned short)nX || (unsigned short)(tPacket.nPoint >> 16) != (unsigned short)nY)
        return 1;
    if (!sub_00000001402D7E10(pPlayer, aFrom, aTo, tItemIds.aIds, 3))
        return 1;

    D2UnitStrc* pThird = SUNIT_GetServerUnit(pGame, 4, tItemIds.aIds[2]);
    ITEMS_SetItemFlag(pThird, 0x4000, 0);
    sub_0000000140347120(pGame, pPlayer, pThird, 1, 0x4000, aTo[2].nMode, aTo[2].nPage, aFrom[2].nBodyLoc, aTo[2].tPoint);
    D2UnitStrc* pSecond = SUNIT_GetServerUnit(pGame, 4, tItemIds.aIds[1]);
    ITEMS_SetItemFlag(pSecond, 0x4000, 0);
    sub_0000000140347120(pGame, pPlayer, pSecond, 1, 0x10, aTo[1].nMode, aTo[1].nPage, aFrom[1].nBodyLoc, aTo[1].tPoint);
    D2UnitStrc* pFirst = SUNIT_GetServerUnit(pGame, 4, tItemIds.aIds[0]);
    ITEMS_SetItemFlag(pFirst, 0x4000, 0);
    SUNIT_MoveItem(pGame, pPlayer, pFirst, 9, 8, aTo[0]);
    sub_0000000140262540(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    return 0;
}
