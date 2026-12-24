#include "D2Assert.h"
#include <emmintrin.h>
#include <cstring>

struct D2PathPointStrc
{
    unsigned short X;
    unsigned short Y;
};
struct D2UnitStrc;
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

    // Where the item is now.
    ItemPosition(D2UnitStrc* pItem);
};
struct D2ItemDataStrc
{
    int dwQualityNo;                          // 0x00
    char unk0x04[0x14];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nInvPage;                 // 0x55
    char unk0x56[0x06];
    unsigned char nPrevPage;                // 0x5C
};
struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    int unk0x08;
    int unk0x0C;
    int nStaticX;                           // 0x10
    int nStaticY;                           // 0x14
};
struct StatList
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
    char unk0x018[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x038
    char unk0x040[0x48];
    StatList* stats;                  // 0x088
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

int sub_00000001402F1B50(void* pUnused, D2UnitStrc* pActor, D2UnitStrc* pTarget, int nMode, bool bFlag);   // 0x00000001402F1B50
// non-original: the link had seen that it keeps none of the addresses it gets.
__declspec(noalias) bool sub_00000001402D8700(D2UnitStrc* pUnit, void* pArg2, ItemPosition* pPosition, void* pArg4, int* pItemIds, unsigned long long nArg6, unsigned long long nItems, bool bArg8);   // 0x00000001402D8700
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
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct Record_140214DE0
{
    char unk0x000[0x12E];
    short wType;                        // 0x12E
    char unk0x130[0x12];
    unsigned char nQuest;                     // 0x142
    char unk0x143[0x04];
    unsigned char hasInventory;                     // 0x147
};
struct Inventory_140240250
{
    unsigned int dwSignature;                 // 0x00
    char unk0x04[0x3C];
    void* pCursorItem;                      // 0x40
    int unk0x48;
    unsigned int nItems;                    // 0x4C
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nStat);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
struct ItemTypeRecord
{
    char unk0x00[0x10];
    unsigned char field_10;                      // 0x10
    unsigned char b11;                      // 0x11
};
ItemTypeRecord* sub_0000000140226B90(unsigned char nVersion, int nId);   // 0x0000000140226B90
int IsA(D2UnitStrc* pItem, int wType);   // 0x000000014022CD00
// iblis: differs the same object under the type this unit uses
void sub_00000001402D45A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem);   // 0x00000001402D45A0
D2UnitStrc* sub_00000001402416D0(Inventory_140240250* pInventory, int wType, D2UnitStrc* pAfter);   // 0x00000001402416D0
void sub_00000001402E4020(D2GameStrc* pGame, D2UnitStrc* pItem);   // 0x00000001402E4020
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840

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

// non-original: keeps the test on the int that the compiler would otherwise fold into the byte.
inline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

__forceinline int UNITS_GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, (nStat << 16) + nLayer, pRecord);
}

__forceinline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

__forceinline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pDynamicPath->nStaticY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

inline Record_140214DE0* ITEMS_GetRecord(D2UnitStrc* pItem)
{
    return sub_0000000140214DE0(pItem->tableIndex, pItem->dwClassId);
}

// non-original: keeps the two tests in one flag, which settles the register of the item flags after it.
inline bool HoldFlag(const bool& bFlag)
{
    bool bValue = bFlag;
    const bool& bHeld = bValue;
    return bHeld;
}

// Whether the item can be used up at all.
inline bool ITEMS_IsUseable(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return false;
    Record_140214DE0* pRecord = ITEMS_GetRecord(pItem);
    D2_ASSERT(pRecord);
    return pRecord->nQuest != 0;
}

__forceinline int ITEMS_GetItemType(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    Record_140214DE0* pRecord = ITEMS_GetRecord(pItem);
    int nType = -1;
    if (pRecord)
        nType = pRecord->wType;
    return nType;
}

inline int ITEMS_IsThrowable(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    ItemTypeRecord* pType = sub_0000000140226B90(pItem->tableIndex, ITEMS_GetItemType(pItem));
    return Keep(!pType ? 0 : pType->field_10);
}

inline bool ITEMS_IsReloaded(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return false;
    ItemTypeRecord* pType = sub_0000000140226B90(pItem->tableIndex, ITEMS_GetItemType(pItem));
    return pType && pType->b11;
}

inline int ITEMS_GetQuality(D2UnitStrc* pItem)
{
    return pItem->dwUnitType == 4 && pItem->pItemData ? pItem->pItemData->dwQualityNo : 0;
}

inline bool ITEMS_IsMagical(D2UnitStrc* pItem)
{
    switch (ITEMS_GetQuality(pItem) - 4)
    {
    case 0:
        return true;
    case 1:
        return true;
    case 2:
        return true;
    case 3:
        return true;
    case 4:
        return true;
    case 5:
        return true;
    }
    return false;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0;
    return Keep(pItem->pItemData->dwItemFlags & dwFlag);
}

inline int ITEMS_GetInvPage(D2UnitStrc* pItem)
{
    // non-original: an empty loop that leaves no code; it settles the register of the item data in the last inlined copy.
    for (int nOnce = 1; nOnce; --nOnce) {}
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0xFF;
        return pItem->pItemData->nInvPage;
    }
    return 0xFF;
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->nBodyLoc;
    }
    return 0;
}

__forceinline int ITEMS_HasSockets(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType != 4)
        return 0;
    Record_140214DE0* pRecord = ITEMS_GetRecord(pItem);
    return Keep(!pRecord ? 0 : pRecord->hasInventory);
}

__forceinline unsigned int INVENTORY_GetItemCount(Inventory_140240250* pInventory)
{
    if (pInventory && pInventory->dwSignature == 0x1020304)
        return pInventory->nItems;
    return 0;
}

// Whether the item holds others (gems in its sockets).
__forceinline bool ITEMS_IsFilled(D2UnitStrc* pItem)
{
    if (!ITEMS_HasSockets(pItem))
        return false;
    if (INVENTORY_GetItemCount((Inventory_140240250*)sub_0000000140236970(pItem)) > 0)
        return true;
    return false;
}

__forceinline ItemPosition::ItemPosition(D2UnitStrc* pItem)
{
    nMode = pItem->mode;
    nPage = ITEMS_GetInvPage(pItem);
    tPoint.X = (unsigned short)UNITS_GetX(pItem);
    tPoint.Y = (unsigned short)UNITS_GetY(pItem);
    nBodyLoc = ITEMS_GetBodyLoc(pItem);
}

// non-original: a struct around the flags, read through a reference, settles their register.
struct MoveFlags
{
    int nValue;
};

// Takes away a thrown stack that is used up and puts the next one of its kind in its place.
// 0x0000000140337B50
void sub_0000000140337B50(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    if (UNITS_GetStat(pItem, 70, 0) > 0)
        return;
    if (UNITS_GetStat(pItem, 125, 0))
    {
        STATLIST_SetUnitStat(pItem, 70, 0, 0);
        return;
    }
    if (!ITEMS_IsUseable(pItem) && !ITEMS_IsThrowable(pItem))
        return;
    if (HoldFlag(IsA(pItem, 45) && ITEMS_IsMagical(pItem)))
    {
        if (ITEMS_CheckItemFlag(pItem, 0x100))
            return;
        sub_00000001402D45A0(pGame, pPlayer, pItem);
        return;
    }

    D2UnitStrc* pNext = nullptr;
    if (ITEMS_IsReloaded(pItem))
    {
        do
        {
            const int wType = ITEMS_GetItemType(pItem);
            Inventory_140240250* pInventory = (Inventory_140240250*)sub_0000000140236970(pPlayer);
            pNext = sub_00000001402416D0(pInventory, wType, pNext);
        } while (pNext && (Keep(pItem->dwClassId) != pNext->dwClassId || ITEMS_CheckItemFlag(pNext, 0x100)));
    }

    ITEMS_SetItemFlag(pItem, 0x4000, 0);
    MoveFlags tFlags;
    tFlags.nValue = ITEMS_IsFilled(pItem) ? 0x21 : 0x20;
    int& nFlags = tFlags.nValue;
    ItemPosition tFrom(pItem);
    int nItemId = pItem->nUnitId;
    sub_0000000140347120(pGame, pPlayer, pItem, nFlags, 0x10, tFrom.nMode, tFrom.nPage, tFrom.nBodyLoc, tFrom.tPoint);
    D2_ASSERT(sub_00000001402D8700(pPlayer, nullptr, &tFrom, nullptr, &nItemId, 0, 1, false));
    sub_00000001402E4020(pGame, pItem);
    if (!pNext)
        return;

    nItemId = pNext->nUnitId;
    ItemPosition tNext(pNext);
    if (!sub_00000001402D7E10(pPlayer, &tNext, &tFrom, &nItemId, 1))
        return;
    ITEMS_SetItemFlag(pNext, 0x4000, 0);
    const D2PathPointStrc tPoint = sub_0000000140237840(pNext);
    const int nBodyLoc = ITEMS_GetBodyLoc(pNext);
    const int nPage = ITEMS_GetInvPage(pNext);
    const int nMode = pNext->mode;
    int nHolds = 1;
    if (pNext->dwUnitType != 4)
        nHolds = 0;
    else if (!ITEMS_IsFilled(pNext))
        nHolds = 0;
    sub_0000000140347120(pGame, pPlayer, pNext, nHolds, 0x8000, nMode, nPage, nBodyLoc, tPoint);
}
