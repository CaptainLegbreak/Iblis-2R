// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

// UNITS_GetDefense (1.14d 0x006223F0 in Source/D2Common/UNITS/Units.cpp, body from Iblis-Codex), D2R form: the record
// getters take the unit's data set, and the shield test looks at both hands of the inventory.

struct ItemData_140281B40
{
    char p00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2StatListStrc
{
    char p000[0x1C];
    int nFlags;                             // 0x01C
    int nState;                             // 0x020
    char p024[0x44];
    D2StatListStrc* pNext;                  // 0x068
    char p070[0x60];
    D2StatListStrc* first;                  // 0x0D0
    D2StatListStrc* second;           // 0x0D8
    char p0E0[0xA50];
    unsigned int aStates[8];                // 0xB30
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char p004[0xC];
    ItemData_140281B40* pItemData;          // 0x010
    char p018[0x70];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Grid_140281B40
{
    char p00[0x18];
    D2UnitStrc** ppItems;                   // 0x18
};
struct Inventory_140281B40
{
    unsigned int dwSignature;               // 0x00
};
struct D2DataTablesStrc
{
    char p000[0x2D0];
    int nStates;                            // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Info;
struct StatRecord;
struct Record_1401B7560
{
    char p000[0x190];
    int dwCalc[2];                          // 0x190
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same object under the type name this unit uses
int BaseStat(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
// iblis: differs the same object under the type name this unit uses
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer);   // 0x0000000140254600
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
Inventory_140281B40* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object under the type this unit uses
Grid_140281B40* INVENTORY_GetGrid(Inventory_140281B40* pInventory, size_t nIndex, const Info* pInfo);   // 0x0000000140285100
// iblis: differs the same object under the type this unit uses
int IsA(D2UnitStrc* pItem, int nType);   // 0x0000000140273980
// iblis: differs the same object under the type name this unit uses
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
// iblis: differs the same object under the type name this unit uses

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline int UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) | nLayer, pRecord);
}

inline int GetStatValue(unsigned char nVersion, D2StatListStrc* pStatList, int nStat, unsigned short nLayer)
{
    StatRecord* pRecord = sub_00000001400F94C0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return BaseStat(pStatList, (nStat << 16) | nLayer, pRecord);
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
    switch (pUnit->dwUnitType)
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

inline D2StatListStrc* GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState)
{
    D2StatListStrc* pStatListEx = GetExtended(pUnit);
    if (!pStatListEx)
        return nullptr;
    for (D2StatListStrc* pStatList = pStatListEx->first; pStatList; pStatList = pStatList->pNext)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    for (D2StatListStrc* pStatList = pStatListEx->second; pStatList; pStatList = pStatList->pNext)
    {
        if (pStatList->nState == nState)
            return pStatList;
    }
    return nullptr;
}

inline int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & nFlag;
    return 0;
}

inline int ITEMS_CanBeEquipped(D2UnitStrc* pItem)
{
    if (!pItem)
        return 0;
    return !ITEMS_CheckItemFlag(pItem, 0x100) && !ITEMS_CheckItemFlag(pItem, 0x4000);
}

inline D2UnitStrc* INVENTORY_GetItemFromBodyLoc(Inventory_140281B40* pInventory, int nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    Grid_140281B40* pGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pGrid)
        return nullptr;
    return pGrid->ppItems[nBodyLoc];
}

// The verified body of 0x140288380: the shield in either hand.
inline int INVENTORY_GetEquippedShield(Inventory_140281B40* pInventory, D2UnitStrc** ppItem)
{
    if (!pInventory)
        return 0;
    if (ppItem)
        *ppItem = nullptr;

    D2UnitStrc* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
    if (ITEMS_CanBeEquipped(pItem) && IsA(pItem, 51))
    {
        if (ppItem)
            *ppItem = pItem;
        return 1;
    }

    pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
    if (ITEMS_CanBeEquipped(pItem) && IsA(pItem, 51))
    {
        if (ppItem)
            *ppItem = pItem;
        return 1;
    }
    return 0;
}

inline int ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;

    if (nValue > 0x100000)
    {
        if (nDivisor > nValue >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue / nDivisor * nMultiplier;
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > nMultiplier >> 4)
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier / nDivisor * nValue;
    }

    return nValue * nMultiplier / nDivisor;
}

// 0x0000000140281B40
int sub_0000000140281B40(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    const unsigned char nVersion = pUnit->tableIndex;
    int nDefense = UnitGetStatValue(pUnit, 31, 0);
    nDefense += UnitGetStatValue(pUnit, 2, 0) / 4;
    int nArmorPercent = UnitGetStatValue(pUnit, 171, 0) + STATLIST_UnitGetItemStatOrSkillStatValue(pUnit, 16, 0);

    if (CheckState(pUnit, 101))
    {
        D2StatListStrc* pStatList = GetStatListFromUnitAndState(pUnit, 101);
        if (pStatList)
        {
            const int nSkillId = GetStatValue(nVersion, pStatList, 350, 0);
            const int nSkillLevel = GetStatValue(nVersion, pStatList, 351, 0);
            if (nSkillId > 0 && nSkillLevel > 0)
            {
                Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nVersion, nSkillId);
                if (pSkillsTxtRecord)
                {
                    Inventory_140281B40* pInventory = sub_000000014027D6D0(pUnit);
                    if (INVENTORY_GetEquippedShield(pInventory, nullptr))
                        nArmorPercent += sub_00000001402C1610(nVersion, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
                }
            }
        }
    }

    if (nDefense > 0)
        nDefense += nDefense * nArmorPercent / 100;
    else
        nDefense += nDefense * nArmorPercent / -100;

    const int nArmorOverridePercent = UnitGetStatValue(pUnit, 182, 0);
    if (nArmorOverridePercent)
        nDefense += ApplyRatio(nDefense, nArmorOverridePercent, 100);
    return nDefense;
}
