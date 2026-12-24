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
    char unk0x20[0xAD0];
    unsigned int aStates[8];                // 0xAF0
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

bool sub_00000001402D7E10(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x00000001402D7E10
// iblis: differs the same object under the type this unit uses
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

int sub_00000001402F1B50(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x00000001402F1B50
bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
// iblis: differs the same object under the type this unit uses
bool sub_00000001402D13C0(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x00000001402D13C0
// iblis: differs the same object under the type this unit uses

struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStates;                            // 0x298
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
    void* cursor;                      // 0x40
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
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
    if (pItem->dwUnitType == 4 && pItem->pItemData)
    {
        if (bSet)
            pItem->pItemData->dwItemFlags |= dwFlag;
        else
            pItem->pItemData->dwItemFlags &= ~dwFlag;
    }
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nPrevPage = nPage;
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
struct Packet_1402F8A80
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOwnerId;                           // 0x05
    unsigned int nFromPage;                 // 0x09
    unsigned int nFromPoint;                // 0x0D
    unsigned int nToPage;                   // 0x11
    unsigned int nToPoint;                  // 0x15
    int bTake;                              // 0x19
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline int GetType(const D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline D2StatListStrc* GetExtended(D2UnitStrc* pUnit)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return nullptr;
    if (pStatList->nFlags >= 0)
        return nullptr;
    return pStatList;
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    if (nState >= GetTables(pUnit->tableIndex)->nStates)
        return 0;
    D2StatListStrc* pStatList = GetExtended(pUnit);
    if (!pStatList)
        return 0;
    const unsigned int nBits = pStatList->aStates[nState >> 5] & (1u << (nState & 31));
    return nBits != 0;
}

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}

// Client packet: moves an item between a page of the player's and one of another player's, either way.
// 0x00000001402F8A80
int sub_00000001402F8A80(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1402F8A80* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1402F8A80));
    Packet_1402F8A80 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    D2UnitStrc* pOther = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
    const int nPacketItemId = tPacket.nItemId;
    int nItemId = nPacketItemId;
    const int nFromPage = tPacket.nFromPage < 5 ? (int)tPacket.nFromPage : 0xFF;
    const int nToPage = tPacket.nToPage < 5 ? (int)tPacket.nToPage : 0xFF;
    ItemPosition tFrom;
    tFrom.nMode = 0;
    tFrom.nPage = nFromPage;
    tFrom.tPoint = MakePoint(tPacket.nFromPoint);
    tFrom.nBodyLoc = 0;
    ItemPosition tTo;
    tTo.nMode = 0;
    tTo.nPage = nToPage;
    tTo.tPoint = MakePoint(tPacket.nToPoint);
    tTo.nBodyLoc = 0;
    const bool bTake = tPacket.bTake != 0;
    D2UnitStrc* pFromUnit = pPlayer;
    D2UnitStrc* pToUnit = pOther;
    if (tPacket.bTake)
    {
        pFromUnit = pOther;
        pToUnit = pPlayer;
    }

    switch (sub_00000001402F1B50(nullptr /* never read; the original value isn't known */, pPlayer, pOther, bTake ? nFromPage : nToPage, !bTake))
    {
    case 1:
    case 2:
    case 3:
    case 4:
        return 1;
    }
    if (nFromPage == nToPage)
        return 1;
    if (INVENTORY_GetCursorItem((Inventory*)sub_0000000140236970(pPlayer)))
        return 1;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nPacketItemId);
    if (!pItem)
        return 1;

    int nX;
    int nY;
    const int nGrid = sub_00000001402385C0(pToUnit, (unsigned char)nToPage, pGame->nVersion != 1);
    void* pInventory = sub_0000000140236970(pToUnit);
    if (!sub_000000014023F460(pInventory, pItem, nGrid, &nX, &nY, (unsigned char)nToPage))
        return 1;
    if ((unsigned short)tPacket.nToPoint != (unsigned short)nX || (unsigned short)(tPacket.nToPoint >> 16) != (unsigned short)nY)
        return 1;
    if (CheckState(pToUnit, 209) && !sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId)->b1BD)
        return 1;
    if (!sub_00000001402D8700(pFromUnit, nullptr, &tFrom, nullptr, &nItemId, 0, 1, false))
        return 1;
    if (!sub_00000001402D13C0(pToUnit, &tTo, &nItemId, 1, false))
    {
        D2_ASSERT(sub_00000001402D13C0(pFromUnit, &tFrom, &nItemId, 1, false));
        return 1;
    }

    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    ITEMS_SetPrevPage(pItem, (unsigned char)tFrom.nPage);
    SUNIT_MoveItem(pGame, pFromUnit, pItem, 0x20, 4, tFrom);
    ITEMS_SetPrevPage(pItem, 0);
    SUNIT_MoveItem(pGame, pToUnit, pItem, 1, 2, tTo);
    sub_0000000140262540(pFromUnit);
    SUNIT_SetUpdate(pFromUnit);
    sub_0000000140262540(pToUnit);
    SUNIT_SetUpdate(pToUnit);
    return 0;
}
