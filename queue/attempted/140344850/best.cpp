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
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int nUnitId;                            // 0x008
    int mode;                               // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char unk0x018[0x110];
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

bool sub_0000000140321300(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItems);   // 0x0000000140321300
// iblis: differs the same object under the type this unit uses
void sub_00000001403923A0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x00000001403923A0
void sub_00000001402AA2B0(D2UnitStrc* pUnit);   // 0x00000001402AA2B0

struct Record
{
    void* a[36];
};
struct Record_14025BCE0
{
    char unk0x00[0x147];
    unsigned char bSocketable;              // 0x147
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x48];
    unsigned int nItems;                    // 0x4C
};
void sub_00000001402E1A40(unsigned char nVersion, int nId, void* pUnused, Record* pOutput);   // 0x00000001402E1A40
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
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

inline void ITEMS_SetPrevPage(D2UnitStrc* pItem, unsigned char nPage)
{
    D2ItemDataStrc* pItemData = pItem && pItem->dwUnitType == 4 ? pItem->pItemData : nullptr;
    if (pItemData)
        pItemData->nPrevPage = nPage;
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
    sub_00000001403923A0(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_140344850
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    unsigned int nBodyLoc;                  // 0x05
};
#pragma pack(pop)

inline int ITEMS_GetSocketable(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
    int nSocketable = !pRecord ? 0 : pRecord->bSocketable;
    // non-original: an empty loop that leaves no code; it keeps the test on the value apart from the null test.
    for (int nOnce = 1; nOnce; --nOnce) {}
    return nSocketable;
}

inline int ITEMS_IsSocketable(D2UnitStrc* pItem)
{
    return pItem && pItem->dwUnitType == 4 ? ITEMS_GetSocketable(pItem) : 0;
}

// Client packet: takes an item off the body and puts it on the cursor.
// 0x0000000140344850
int sub_0000000140344850(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_140344850* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140344850));
    Packet_140344850 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    int nItemId = tPacket.nItemId;
    int bHasItems = 0;
    const int nBodyLoc = tPacket.nBodyLoc < 11 ? tPacket.nBodyLoc : 0;
    ItemPosition tFrom;
    tFrom.nMode = 1;
    tFrom.nPage = 0xFF;
    tFrom.tPoint.X = (unsigned short)nBodyLoc;
    tFrom.tPoint.Y = 0;
    tFrom.nBodyLoc = nBodyLoc;
    ItemPosition tTo;
    Record tRecord;
    sub_00000001402E1A40(pGame->nVersion, 2, nullptr /* never read; the original value isn't known */, &tRecord);
    if (!sub_0000000140321300(pPlayer, &tFrom, &tTo, &nItemId, 1))
        return 1;

    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    if (ITEMS_IsSocketable(pItem))
    {
        Inventory* pInventory = (Inventory*)sub_000000014027D6D0(pItem);
        if (pInventory && pInventory->signature == 0x1020304 && pInventory->nItems > 0)
            bHasItems = 1;
    }
    sub_00000001403923A0(pGame, pPlayer, pItem, bHasItems, 0x10, tTo.nMode, tTo.nPage, tFrom.nBodyLoc, tTo.tPoint);
    sub_00000001402AA2B0(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    return 0;
}
