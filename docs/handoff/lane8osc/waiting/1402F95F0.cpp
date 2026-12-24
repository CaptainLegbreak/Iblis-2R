#include "D2Assert.h"
#include <emmintrin.h>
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

// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D7E10(D2UnitStrc* pPlayer, ItemPosition* pFrom, ItemPosition* pTo, int* pItemIds, size_t nItemCount);   // 0x00000001402D7E10
// iblis: differs the same object under the type this unit uses
void sub_0000000140347120(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nArg4, int nArg5, int nMode, int nPage, int nBodyLoc, D2PathPointStrc tPosition);   // 0x0000000140347120
void sub_0000000140262540(D2UnitStrc* pUnit);   // 0x0000000140262540

struct Record
{
    void* a[36];
};
struct Record_140214DE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;              // 0x147
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char unk0x04[0x48];
    unsigned int nItemCount;                    // 0x4C
};
void sub_0000000140297AD0(unsigned char nVersion, int nId, void* pUnused, Record* pOutput);   // 0x0000000140297AD0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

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
    sub_0000000140347120(pGame, pUnit, pItem, nArg4, nArg5, tTo.nMode, tTo.nPage, tTo.nBodyLoc, tTo.tPoint);
}

#pragma pack(push, 1)
struct Packet_1402F95F0
{
    unsigned char nId;                      // 0x00
    int nItemId;                            // 0x01
    unsigned int nBodyLoc;                  // 0x05
};
#pragma pack(pop)

// non-original: keeps the test on the int, through a vector register that leaves no code.
__forceinline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

// Whether the item holds others (gems in its sockets).
inline int ITEMS_HasItems(D2UnitStrc* pItem)
{
    if (!pItem || Keep(pItem->dwUnitType) != 4)
        return 0;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
    if (!Keep(!pRecord ? 0 : pRecord->hasInventory))
        return 0;
    Inventory* pInventory = (Inventory*)sub_0000000140236970(pItem);
    if (pInventory && pInventory->signature == 0x1020304 && pInventory->nItemCount > 0)
        return 1;
    return 0;
}

// Client packet: takes an item off the body and puts it on the cursor.
// 0x00000001402F95F0
int sub_00000001402F95F0(D2GameStrc* pGame, D2UnitStrc* pPlayer, const Packet_1402F95F0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_1402F95F0));
    Packet_1402F95F0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    int nItemId = tPacket.nItemId;
    const int nBodyLoc = tPacket.nBodyLoc < 11 ? tPacket.nBodyLoc : 0;
    ItemPosition tFrom;
    tFrom.nMode = 1;
    tFrom.nPage = 0xFF;
    tFrom.tPoint.X = (unsigned short)nBodyLoc;
    tFrom.tPoint.Y = 0;
    tFrom.nBodyLoc = nBodyLoc;
    ItemPosition tTo;
    Record tRecord;
    sub_0000000140297AD0(pGame->nVersion, 2, nullptr /* never read; the original value isn't known */, &tRecord);
    if (!sub_00000001402D7E10(pPlayer, &tFrom, &tTo, &nItemId, 1))
        return 1;

    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        pItem->pItemData->dwItemFlags &= ~0x4000u;
    const int bHasItems = ITEMS_HasItems(pItem);
    sub_0000000140347120(pGame, pPlayer, pItem, bHasItems, 0x10, tTo.nMode, tTo.nPage, tFrom.nBodyLoc, tTo.tPoint);
    sub_0000000140262540(pPlayer);
    SUNIT_SetUpdate(pPlayer);
    return 0;
}
