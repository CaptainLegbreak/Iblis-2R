// 0x00000001403CEBA0  Source/D2Common/Items/ItemMods.cpp
// Adapted from Iblis-Codex ITEMMODS_PropertyFunc19 (1.14d, charged skill): the skill comes from the property's
// layer, its level from the property's max (0: from the item level and the skill's required level, capped at its
// max level; negative: one level per -max share of the levels above the requirement), its charges from the min
// (0: 5; negative: scaled by the level), and the current charges are rolled from the item seed. D2R takes the
// data-table set first, asserts the property, the skill id and the record, and returns 1.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2StatListStrc;
struct D2SkillsTxt;

struct D2PropertyStrc
{
    int nProperty;                                   // +0x00
    int nLayer;                                      // +0x04
    int nMin;                                        // +0x08
    int nMax;                                        // +0x0C
};

struct D2DataTables
{
    char _unk0x0000[0x11B8];
    unsigned long long nSkillsTxtRecordCount;                // +0x11B8
    char _unk0x11C0[0x310];
    int nStuff;                                      // +0x14D0
    unsigned short nShiftedStuff;                    // +0x14D4
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet);   // 0x0000000140300A90
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int SKILLS_GetLevelRequirementForCharges(unsigned char nDataSet, int nSkillId);   // 0x00000001403380E0
int sub_0000000140214220(unsigned char nDataSet, int nSkillId);   // 0x0000000140214220
int sub_000000014036CCF0(D2UnitStrc* pItem);   // 0x000000014036CCF0
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem);   // 0x000000014036CC80
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
D2StatListStrc* ITEMMODS_GetOrCreateStatList(D2UnitStrc* pOwner, D2UnitStrc* hItem, int nState, unsigned int nFlags);   // 0x00000001403D5230
void STATLIST_SetStatIfListIsValid(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7C00
// iblis: differs the callers pass the data set first (ecx is the byte), as the verified callers declare it (0x14051DE30)

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))

// 0x00000001403CEBA0
int sub_00000001403CEBA0(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStatId, int nApplyType, int nState, unsigned int fStatList)
{
#line 979 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pProperty);
    if (!pProperty)
    {
        return 0;
    }

    const int nSkillId = pProperty->nLayer;
#line 986 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(nSkillId >= 0 && nSkillId < NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nSkillsTxtRecordCount));
    if (nSkillId < 0 || nSkillId >= NarrowCast<int>(DATATBLS_GetDataTables(nDataSet)->nSkillsTxtRecordCount))
    {
        return 0;
    }

    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
#line 992 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pSkillsTxtRecord);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    int nSkillLevel = pProperty->nMax;
    if (nSkillLevel == 0)
    {
        nSkillLevel = (sub_000000014036CCF0(pItem) - SKILLS_GetLevelRequirementForCharges(nDataSet, nSkillId)) / 4 + 1;
        nSkillLevel = D2_MIN(D2_MAX(nSkillLevel, 1), sub_0000000140214220(nDataSet, nSkillId));
    }
    else if (nSkillLevel < 0)
    {
        const int nRequiredLevel = SKILLS_GetLevelRequirementForCharges(nDataSet, nSkillId);
        int nDivisor = 99 - nRequiredLevel;
        if (nDivisor < 1)
        {
            nDivisor = 1;
        }

        nDivisor = -(nDivisor / nSkillLevel);
        if (nDivisor < 1)
        {
            nDivisor = 1;
        }

        nSkillLevel = (sub_000000014036CCF0(pItem) - nRequiredLevel) / nDivisor;
        if (nSkillLevel <= 0)
        {
            nSkillLevel = 1;
        }
    }

    int nCharges = pProperty->nMin;
    if (nCharges == 0)
    {
        nCharges = 5;
    }
    else if (nCharges < 0)
    {
        nCharges = -nCharges;
        nCharges += nCharges * nSkillLevel / 8;
    }

    nCharges = D2_MIN(D2_MAX(nCharges, 1), 255);

    const int nCurrentCharges = SEED_RollLimitedRandomNumber(ITEMS_GetItemSeed(pItem), nCharges - nCharges / 8) + nCharges / 8 + 1;
    D2StatListStrc* pStatList = ITEMMODS_GetOrCreateStatList(pUnit, pItem, nState, fStatList);
    const D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
    STATLIST_SetStatIfListIsValid(nDataSet, pStatList, nStatId, (nCurrentCharges & 0xFF) + (nCharges << 8), (unsigned short)((nSkillId << pDataTables->nStuff) + (pDataTables->nShiftedStuff & nSkillLevel)));
    return 1;
}
