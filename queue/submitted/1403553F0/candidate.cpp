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

    // On the cursor (0x14028A520).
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

void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x00000001403923A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

int sub_000000014033C780(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x000000014033C780
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_0000000140321BF0(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x0000000140321BF0
// iblis: differs the same object under the type this unit uses
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_000000014031A990(D2UnitStrc* pUnit, ItemPosition* pPosition, int* pItemIds, int nItems, bool bArg5);   // 0x000000014031A990
// iblis: differs the same object under the type this unit uses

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
struct Record_14025BCE0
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
int sub_0000000140287520(void* pInventory, D2UnitStrc* pItem, int* pSlot, unsigned char nArg4);   // 0x0000000140287520
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x0000000140377260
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
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->nUnitId == nUnitId)
            return pUnit;
    return nullptr;
}

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->nPrevPage = nPage;
}

// non-original: the test in a flag of its own, which settles the registers of the whole function.
inline bool HoldFlag(D2UnitStrc* pUnit)
{
    bool bValue = pUnit != nullptr;
    bool& bHeld = bValue;
    return bHeld;
}

inline void UNITS_SetUpdateFlag(D2UnitStrc* pUnit, unsigned int nFlag)
{
    if (pUnit)
        pUnit->secondaryFlags |= nFlag;
}

inline void SUNIT_SetUpdate(D2UnitStrc* pUnit)
{
    if (HoldFlag(pUnit))
    {
        UNITS_SetUpdateFlag(pUnit, 1);
        if (pUnit->dwUnitType == 0)
            UNITS_SetUpdateFlag(pUnit, 2);
    }
}

inline void SUNIT_MoveItem(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, const ItemPosition& tTo)
{
    sub_00000001403923A0(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_1403553F0
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    int nOwnerId;                           // 0x05
    unsigned int nFromPage;                 // 0x09
    unsigned int nFromPoint;                // 0x0D
    unsigned short nSlot;                   // 0x11
    unsigned short unk0x13;                 // 0x13
};
#pragma pack(pop)

inline D2PathPointStrc MakePoint(unsigned int nPoint)
{
    D2PathPointStrc tPoint;
    tPoint.X = (unsigned short)nPoint;
    tPoint.Y = (unsigned short)(nPoint >> 16);
    return tPoint;
}

inline void* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory && pInventory->signature == 0x1020304)
        return pInventory->cursor;
    return nullptr;
}

inline int GetPacketPage(unsigned int nPage)
{
    return nPage < 5 ? (int)nPage : 0xFF;
}

inline void SetGridPosition(ItemPosition& tPosition, int nPage, D2PathPointStrc tPoint)
{
    tPosition.nMode = 0;
    tPosition.nPage = nPage;
    tPosition.tPoint = tPoint;
    tPosition.nBodyLoc = 0;
}

// Client packet: puts an item from a page of the player, or of someone they trade with, in the belt.
// 0x00000001403553F0
int sub_00000001403553F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1403553F0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1403553F0));
    Packet_1403553F0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    const int nPacketItemId = tPacket.nItemId;
    int nItemId = nPacketItemId;
    ItemPosition tFrom;
    SetGridPosition(tFrom, GetPacketPage(tPacket.nFromPage), MakePoint(tPacket.nFromPoint));
    ItemPosition tTo;
    tTo.nMode = 2;
    tTo.nPage = 0xFF;
    tTo.tPoint.X = tPacket.nSlot;
    tTo.tPoint.Y = 0;
    tTo.nBodyLoc = 0;
    D2UnitStrc* pSource = pPlayer;
    D2UnitStrc* pOther = nullptr;
    if (tPacket.nOwnerId != -1)
    {
        pOther = SUNIT_GetServerUnit(pGame, 0, tPacket.nOwnerId);
        if (pOther)
        {
            switch (sub_000000014033C780(nullptr /* never read; the original value isn't known */, pPlayer, pOther, tFrom.nPage, false))
            {
            case 1:
                return 1;
            case 2:
                D2_ASSERT(false);
                return 1;
            case 3:
            case 4:
                return 1;
            }
            pSource = pOther;
        }
    }
    if (INVENTORY_GetCursorItem((Inventory*)sub_000000014027D6D0(pPlayer)))
        return 1;
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nPacketItemId);
    if (!pItem)
        return 1;

    int nSlot = 0;
    if (!sub_0000000140287520(sub_000000014027D6D0(pPlayer), pItem, &nSlot, 1))
        return 1;
    if ((unsigned short)nSlot != tPacket.nSlot)
        return 1;
    if (!sub_0000000140321BF0(pSource, nullptr, &tFrom, nullptr, &nItemId, 0, 1, false))
        return 1;
    if (!sub_000000014031A990(pPlayer, &tTo, &nItemId, 1, false))
    {
        D2_ASSERT(sub_000000014031A990(pSource, &tFrom, &nItemId, 1, false));
        return 1;
    }

    ITEMS_SetPrevPage(pItem, (unsigned char)tFrom.nPage);
    SUNIT_MoveItem(pGame, pSource, pItem, 0x20, 4, tFrom);
    ITEMS_SetPrevPage(pItem, 0);
    SUNIT_MoveItem(pGame, pPlayer, pItem, 0, 0x400, tTo);
    sub_00000001402AA2B0(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    if (pSource == pOther)
    {
        sub_00000001402AA2B0(pOther);
        SUNIT_SetUpdate(pOther);
    }
    return 0;
}
