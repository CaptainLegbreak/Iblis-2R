#include "D2Assert.h"
#include <intrin.h>

struct D2UnitStrc;
struct StatList;
struct Unit;
struct Result_14016B530
{
    long long nValue;                       // 0x00
};
struct StatRecord;
struct Record_14025BCE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;             // 0x147
    char unk0x148[0x78];
};
struct D2GameStrc
{
    char unk0x0000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x0107[0x2129];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};
struct D2ItemDataStrc
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x32];
    unsigned short w4E;                     // 0x4E
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x70];
    StatList* stats;                        // 0x88
    char unk0x90[0xC8];
    D2UnitStrc* pListNext;                  // 0x158
    char unk0x160[0x5D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0x48];
    unsigned int nItemCount;                // 0x4C
};
int sub_000000014026E6D0(D2UnitStrc* pItem);   // 0x000000014026E6D0
StatRecord* sub_00000001400F94C0(unsigned char, int);   // 0x00000001400F94C0
int GetTotal(StatList*, int, StatRecord*);   // 0x0000000140250F10
int sub_00000001402726B0(D2UnitStrc* pItem);   // 0x00000001402726B0
int sub_00000001402751B0(D2UnitStrc* pItem, D2UnitStrc* pOther);   // 0x00000001402751B0
int sub_0000000140272A50(D2UnitStrc* pItem);   // 0x0000000140272A50
int IsA(void* pItem, int nItemType);   // 0x0000000140273980
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
int sub_000000014026E470(D2UnitStrc* pUnit);   // 0x000000014026E470
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
int sub_0000000140286420(void* pInventory, Unit* pItem, int nRecord, Result_14016B530* pX, Result_14016B530* pY, unsigned char nPage);   // 0x0000000140286420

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
inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}
inline int STATLIST_UnitGetStatValue(const D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* stats = pUnit->stats;
    if (!stats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->nItemsTxtVersion, nStat);
    if (!pRecord)
        return 0;
    return GetTotal(stats, (nStat << 16) + nLayer, pRecord);
}
inline unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4)
    {
        if (!pItem->pItemData)
            return 0;
        return pItem->pItemData->w4E;
    }
    return 0;
}
inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
inline int ITEMS_HasInventoryValue(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory;
}
inline int ITEMS_HasInventory(D2UnitStrc* pItem) { return ITEMS_HasInventoryValue(pItem); }
// Non-original: the way through a vector register (no code comes of it) keeps the flag as a value, as the original does.
__forceinline int Keep(int n) { return _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)); }
inline unsigned long long INVENTORY_GetItemCount(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return 0;
    return pInventory->nItemCount;
}
inline unsigned long long ITEMS_GetSocketedCount(D2UnitStrc* pItem)
{
    return !sub_000000014027D6D0(pItem) ? 0 : INVENTORY_GetItemCount(static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pItem)));
}

__forceinline int INVENTORY_HasRoom(void* pInventory, D2UnitStrc* pItem, int nRecord, Result_14016B530* pX, Result_14016B530* pY, unsigned char nPage)
{
    return sub_0000000140286420(pInventory, reinterpret_cast<Unit*>(pItem), nRecord, pX, pY, nPage);
}

// What happens when one item is put on another: 1 and 2 for a stack with room (by type and format, or by the general
// rule), 3 for a filler and an item with a free socket, 4 for a cube with room, 0 for nothing.
// 0x00000001403459D0
int sub_00000001403459D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nItemId, int nTargetId)
{
    D2UnitStrc* pItem = SUNIT_GetServerUnit(pGame, 4, nItemId);
    D2UnitStrc* pTarget = SUNIT_GetServerUnit(pGame, 4, nTargetId);
    if (!pItem || !pTarget)
        return 0;
    if (sub_000000014026E6D0(pItem) == 0x16 && sub_000000014026E6D0(pTarget) == 0x12
        && STATLIST_UnitGetStatValue(pTarget, 0x46, 0) < sub_00000001402726B0(pTarget)
        && ITEMS_GetItemFormat(pItem) == ITEMS_GetItemFormat(pTarget))
        return 1;
    if (sub_00000001402751B0(pTarget, pItem) && STATLIST_UnitGetStatValue(pTarget, 0x46, 0) < sub_00000001402726B0(pTarget))
        return 2;
    const int nSockets = static_cast<unsigned char>(sub_0000000140272A50(pTarget));
    if (IsA(pItem, 0x35) && ITEMS_CheckItemFlag(pItem, 0x10) && ITEMS_CheckItemFlag(pTarget, 0x10)
        && ITEMS_CheckItemFlag(pTarget, 0x800) && Keep(ITEMS_HasInventory(pTarget)) != 0
        && (nSockets & 0xFF) > (unsigned int)ITEMS_GetSocketedCount(pTarget))
        return 3;
    if (sub_000000014026E470(pTarget) == 0x20786F62)
    {
        Result_14016B530 tUnused;
        const int nRecord = sub_000000014027F560(pPlayer, 3, pGame->nItemsTxtVersion != 1);
        if (INVENTORY_HasRoom(sub_000000014027D6D0(pPlayer), pItem, nRecord, &tUnused, &tUnused, 3))
            return 4;
    }
    return 0;
}
