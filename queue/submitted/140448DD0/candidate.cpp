#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2StatListStrc;
struct StatRecord_1400F94C0;

struct D2SkillsTxtId
{
    short nSkillId;                         // 0x00
};

struct D2SkillStrc
{
    D2SkillsTxtId* pSkillsTxt;              // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char _unk0x10[0x38 - 0x10];
    int nSkillLevel;                        // 0x38
    char _unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
    char _unk0x48[0x4C - 0x48];
    int bExcludeFromHighest;                // 0x4C
};

struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2UnitStrc
{
    char _unk0x00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1BD - 0x108];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2DamageStrc
{
    char _unk0x00[0x04];
    unsigned short wResultFlags;            // 0x04
    char _unk0x06[0x18 - 0x06];
    int nTickCount;                       // 0x18
    char _unk0x1C[0x118 - 0x1C];
    int dwColdLen;                          // 0x118
    int dwFrzLen;                           // 0x11C
};

struct Record_1401B7560
{
    char _unk0x00[0x74];
    short wAuraStat[6];                     // 0x74
    char _unk0x80[0x190 - 0x80];
    int dwCalc1;                            // 0x190
    char _unk0x194[0x1B8 - 0x194];
    int dwParam[5];                         // 0x1B8
    char _unk0x1CC[0x284 - 0x1CC];
    unsigned char nElement;                   // 0x284
};

struct D2ExperienceTxt
{
    int nMaxLevel;                          // 0x00
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1298];
    int nItemStatCostTxtRecordCount;        // 0x1298
    char _unk0x129C[0x1500 - 0x129C];
    D2ExperienceTxt* pLimit_1500;        // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250EA0(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250EA0
// iblis: differs the same object, seen through the types this unit names
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140292180(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x0000000140292180
// iblis: differs the same object, seen through the types this unit names
int sub_00000001403B5C20(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x00000001403B5C20
// iblis: differs the same object, seen through the types this unit names
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610
void sub_00000001403B0620(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nElementalType, int nDamage, int nLength, int* pResistStatId, int* pElementalType);   // 0x00000001403B0620
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit)
{
    if (!pUnit)
    {
        return 0;
    }
    return pUnit->nDataSet;
}

inline int STATLIST_GetStatValue(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250EA0(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline D2SkillStrc* SKILLS_GetHighestLevelSkillFromSkillId(D2UnitStrc* pUnit, const int& nSkillId)
{
    D2_ASSERT(pUnit);
    if (!pUnit->pSkills)
    {
        return nullptr;
    }

    D2SkillStrc* pSkill = pUnit->pSkills->pFirstSkill;
    if (!pSkill)
    {
        return nullptr;
    }
    D2SkillStrc* pHighestLevelSkill = nullptr;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->bExcludeFromHighest == 0)
        {
            if (!pHighestLevelSkill)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pSkill->nOwnerGUID == -1)
            {
                pHighestLevelSkill = pSkill;
            }
            else if (pHighestLevelSkill->nOwnerGUID != -1 && pSkill->nSkillLevel > pHighestLevelSkill->nSkillLevel)
            {
                pHighestLevelSkill = pSkill;
            }
        }
    }
    return pHighestLevelSkill;
}

inline int DATATBLS_GetMaxLevel(unsigned char nDataSet)
{
    return DATATBLS_GetDataTables(nDataSet)->pLimit_1500->nMaxLevel;
}

inline const int& D2Max(const int& a, const int& b)
{
    return a < b ? b : a;
}

inline const int& D2Min(const int& a, const int& b)
{
    return b < a ? b : a;
}

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
    {
        return 0;
    }

    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
    {
        nLevel += sub_0000000140292180(pUnit, pSkill, 0);
    }
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nDataSet));
}

inline int SKILLDESC_GetSkillParamFive(unsigned char nDataSet, int nSkillId)
{
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    return pSkillsTxtRecord->dwParam[4];
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

// Turns part of a hit's physical damage into the element of a charged-up skill.
// After Iblis-Codex's SKILLS_ApplyProgressiveElementalConversion.
// 0x0000000140448DD0
void SKILLS_ApplyProgressiveElementalConversion(D2GameStrc* pGame, D2UnitStrc* pUnit, D2StatListStrc* pStatList, D2DamageStrc* pDamage)
{
    const int nSkillId = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 350, 0);
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return;
    }

    int nSkillLevel = STATLIST_GetStatValue(UNITS_GetDataSet(pUnit), pStatList, 351, 0);
    const int nMaxSkillLevel = SKILLS_GetSkillLevel(pUnit, SKILLS_GetHighestLevelSkillFromSkillId(pUnit, nSkillId), 1);
    if (nMaxSkillLevel > nSkillLevel)
    {
        nSkillLevel = nMaxSkillLevel;
    }

    if (nSkillLevel <= 0 || pSkillsTxtRecord->wAuraStat[0] < 0 || pSkillsTxtRecord->wAuraStat[0] >= DATATBLS_GetDataTables(pGame->nDataSet)->nItemStatCostTxtRecordCount)
    {
        return;
    }

    const int nValue = STATLIST_GetStatValue(pUnit->nDataSet, pStatList, pSkillsTxtRecord->wAuraStat[0], 0);
    if (nValue <= 0)
    {
        return;
    }

    sub_00000001403B5C20(pUnit, pDamage, nSkillId, nSkillLevel);
    if (pSkillsTxtRecord->nElement == 4 && nValue == 3)
    {
        const int nDivisor = SKILLDESC_GetSkillParamFive(pGame->nDataSet, nSkillId);
        if (nDivisor)
        {
            pDamage->dwFrzLen += pDamage->dwColdLen / nDivisor;
        }
    }

    pDamage->wResultFlags |= 0x4000;

    int nPercentage = sub_00000001402C1610(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
    if (nPercentage > 0)
    {
        nPercentage = nPercentage < 100 ? nPercentage : 100;
        const int nBaseDamage = pDamage->nTickCount;
        int nDamage = DATATBLS_ApplyRatio(nBaseDamage, nPercentage, 100);
        nDamage = nDamage < nBaseDamage ? nDamage : nBaseDamage;
        pDamage->nTickCount = nBaseDamage - nDamage;
        sub_00000001403B0620(pUnit, pDamage, pSkillsTxtRecord->nElement, nDamage, 0, nullptr, nullptr);
    }
}
