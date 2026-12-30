
#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2ItemDataStrc
{
    char unk0x00[4];
    D2SeedStrc tSeed;                       // 0x04
    char unk0x0C[0x38 - 0x0C];
    int nItemLevel;                         // 0x38
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x010
};
struct D2SkillsTxt
{
    char unk0x000[0x184];
    short nMaxLevel;                        // 0x184
    char unk0x186[0x214 - 0x186];
    short wReqLevel;                        // 0x214
    char unk0x216[0x2EC - 0x216];
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11B0];
    D2SkillsTxt* pRecords_11E8;                // 0x11B0
    unsigned long long nRecords_11E8;   // 0x11B8
    char unk0x11C0[0x14D0 - 0x11C0];
    unsigned int nStuff;                    // 0x14D0
    unsigned int skillMask;             // 0x14D4
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct D2PropertyStrc
{
    int nProperty;                          // 0x00
    int nLayer;                             // 0x04
    int nMin;                               // 0x08
    int nMax;                               // 0x0C
};
struct StatList;
D2SkillsTxt* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs the same object, seen through the types this unit names
StatList* sub_0000000140283DB0(D2UnitStrc* pOwner, D2UnitStrc* pFallback, int nState, int nFlags);   // 0x0000000140283DB0
// iblis: differs the same object, seen through the types this unit names
int STATLIST_SetStatValue(unsigned char version, StatList* p, int stat, int value, unsigned short layer);   // 0x000000014020E3E0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DATATBLS_GetNumSkills(unsigned char nVersion)
{
    return (int)DATATBLS_GetDataTables(nVersion)->nRecords_11E8;
}
__forceinline int UNITS_GetType(const D2UnitStrc* pUnit) { return pUnit ? pUnit->dwUnitType : 6; }
__forceinline int ITEMS_GetItemLevel(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 1;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return 1;
    if (pItemData->nItemLevel < 1)
        pItemData->nItemLevel = 1;
    return pItemData->nItemLevel;
}
__forceinline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return nullptr;
    return &pItemData->tSeed;
}
__forceinline int SKILLS_GetReqLevel(unsigned char nVersion, int nSkill)
{
    D2SkillsTxt* pSkill = sub_0000000140067390(nVersion, nSkill);
    if (!pSkill)
        return 0x7FFFFFFF;
    return pSkill->wReqLevel;
}
__forceinline int SKILLS_GetMaxLevel(unsigned char nVersion, int nSkill)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (nSkill < 0 || (unsigned long long)nSkill >= pDataTables->nRecords_11E8)
        return 20;
    const int nMaxLevel = pDataTables->pRecords_11E8[nSkill].nMaxLevel;
    if (nMaxLevel <= 0)
        return 20;
    return nMaxLevel;
}
__forceinline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long n = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = (unsigned int)(n >> 32);
    pSeed->nLowSeed = (unsigned int)n;
    return n;
}
__forceinline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return (unsigned int)SEED_Roll(pSeed) % (unsigned int)nMax;
    return (unsigned int)SEED_Roll(pSeed) & (nMax - 1);
}
__forceinline int AtLeast(int n) { if (n < 1) return 1; return n; }
#define MAX2(a, b) ((a) > (b) ? (a) : (b))
#define MIN2(a, b) ((a) < (b) ? (a) : (b))

// Gives an item charges of a skill: works out the level (by the item's level where the property leaves it open) and the number of charges.
// 0x00000001402855B0
int sub_00000001402855B0(unsigned char nVersion, long long nArg2, D2UnitStrc* pUnit, D2UnitStrc* pItem, D2PropertyStrc* pProperty, int nStat, int bRemove, int nState, int nFlags)
{
    if (!pProperty)
        return 0;
    const int nSkill = pProperty->nLayer;
    if (nSkill < 0 || nSkill >= DATATBLS_GetNumSkills(nVersion))
        return 0;
    if (!sub_0000000140067390(nVersion, nSkill))
        return 0;
    int nLevel = pProperty->nMax;
    if (nLevel == 0)
    {
        const int nItemLevel = ITEMS_GetItemLevel(pItem);
        nLevel = nItemLevel - SKILLS_GetReqLevel(nVersion, nSkill);
        nLevel = nLevel / 4 + 1;
        nLevel = MAX2(nLevel, 1) < SKILLS_GetMaxLevel(nVersion, nSkill) ? MAX2(nLevel, 1) : SKILLS_GetMaxLevel(nVersion, nSkill);
    }
    else if (nLevel < 0)
    {
        const int nReqLevel = SKILLS_GetReqLevel(nVersion, nSkill);
        int nStep = 99 - nReqLevel;
        if (nStep < 1)
            nStep = 1;
        nStep = nStep / -nLevel;
        if (nStep < 1)
            nStep = 1;
        nLevel = (ITEMS_GetItemLevel(pItem) - nReqLevel) / nStep;
        if (nLevel <= 0)
            nLevel = 1;
    }
    int nCharges = pProperty->nMin;
    if (nCharges == 0)
    {
        nCharges = 5;
    }
    else if (nCharges < 0)
    {
        nCharges = -nCharges;
        nCharges += nCharges * nLevel / 8;
    }
    nCharges = MAX2(nCharges, 1) < 255 ? MAX2(nCharges, 1) : 255;
    const int nRoll = (int)SEED_RollLimited(ITEMS_GetItemSeed(pItem), nCharges - nCharges / 8);
    const int nCurrent = nRoll + nCharges / 8 + 1;
    StatList* pStatList = sub_0000000140283DB0(pUnit, pItem, nState, nFlags);
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
    if (pStatList)
        STATLIST_SetStatValue(nVersion, pStatList, nStat, (nCurrent & 0xFF) + (nCharges << 8), (unsigned short)((nLevel & pDataTables->skillMask) + (nSkill << pDataTables->nStuff)));
    return 1;
}
