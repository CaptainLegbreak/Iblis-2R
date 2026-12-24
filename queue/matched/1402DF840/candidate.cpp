#include "D2Assert.h"

struct D2StatListStrc;
struct StatRecord_1400DD5D0;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    D2SeedStrc tSeed;                       // 0x04
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char _unk0x08[0x10 - 0x08];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2ItemDropStrc
{
    char _unk0x00[0x54];
    unsigned int dwFlags1;                  // 0x54
    char _unk0x58[0xC0 - 0x58];
    unsigned int dwFlags2;                  // 0xC0
};

struct D2ItemsTxt
{
    char _unk0x00[0x13A];
    unsigned char nQuest;                   // 0x13A
};

int IsA(D2UnitStrc* pItem, int nItemType);   // 0x000000014022CD00
// iblis: differs the same object, seen through the types this unit names
int sub_000000014022BB30(D2UnitStrc* pItem);   // 0x000000014022BB30
D2ItemsTxt* sub_0000000140214DE0(unsigned char nVersion, int nItemId);   // 0x0000000140214DE0
// iblis: differs the same object, seen through the types this unit names
void ITEMMODS_ApplyEthereal(D2UnitStrc* pItem);   // 0x0000000140286B60
StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB00(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB00
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object, seen through the types this unit names
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x000000014020E5D0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = (unsigned long long)pSeed->nHighSeed + (unsigned long long)pSeed->nLowSeed * 0x6AC690C5;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
    {
        return 0;
    }
    if ((nMax - 1) & nMax)
    {
        return SEED_RollRandomNumber(pSeed) % nMax;
    }
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    return (pItem && pItem->dwUnitType == 4 && pItem->pItemData) ? pItem->pItemData : nullptr;
}

inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (D2ItemDataStrc* pItemData = ITEMS_GetItemData(pItem))
    {
        return pItemData->dwQualityNo;
    }

    return 2;
}

inline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (D2ItemDataStrc* pItemData = pItem->pItemData)
        {
            return &pItemData->tSeed;
        }
        else
        {
            return nullptr;
        }
    }
    return nullptr;
}

inline int ITEMS_IsQuestItem(D2UnitStrc* pItem)
{
    D2_ASSERT(pItem);
    D2_ASSERT(pItem->dwUnitType == 4);

    const D2ItemsTxt* pItemsTxtRecord = sub_0000000140214DE0(pItem->nDataSet, pItem->dwClassId);
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->nQuest;
}

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    return sub_000000014020BB00(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

// Makes a dropped weapon or armour ethereal, in one of twenty drops or when the drop asks for it, and cuts its durability.
// After Iblis-Codex's ITEMS_MakeEthereal.
// 0x00000001402DF840
void ITEMS_MakeEthereal(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    if (pItemDrop->dwFlags2 & 2)
    {
        return;
    }

    if (!IsA(pItem, 0x2D) && !IsA(pItem, 0x32))
    {
        return;
    }

    if (!sub_000000014022BB30(pItem))
    {
        return;
    }

    switch (ITEMS_GetItemQuality(pItem))
    {
    case 1:
    case 5:
        return;
    }

    if (ITEMS_IsQuestItem(pItem))
    {
        return;
    }

    int bApplyEthereality = 0;
    if (SEED_RollRandomNumber(ITEMS_GetItemSeed(pItem)) % 100 < 5)
    {
        bApplyEthereality = 1;
    }

    if (pItemDrop->dwFlags1 & 0x400000)
    {
        bApplyEthereality = 1;
    }

    if ((pItemDrop->dwFlags2 & 4) || bApplyEthereality)
    {
        ITEMMODS_ApplyEthereal(pItem);
        if (sub_000000014022BB30(pItem))
        {
            const int nMaxDurability = STATLIST_GetUnitBaseStat(pItem, 73, 0) / 2 + 1;
            STATLIST_SetUnitStat(pItem, 73, nMaxDurability, 0);
            const int nDurability = STATLIST_UnitGetStatValue(pItem, 73, 0);
            STATLIST_SetUnitStat(pItem, 72, nDurability, 0);
        }
    }
}
