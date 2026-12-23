#include "D2Assert.h"
#include "D2R/SkillLevel.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x20];
    D2SeedStrc pSeed;                       // 0x028
    char unk0x30[0x18D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2SkillStrc
{
    char unk0x00[0x38];
    int nSkillLevel;                        // 0x38
    char unk0x3C[0x8];
    int nOwnerGUID;                         // 0x44
};
struct Record_1401B7560
{
    char unk0x00[0x2C];
    char nGroup;                        // 0x2C
    char unk0x2D[0x1FB];
    unsigned char nManaShift;               // 0x228
    char unk0x229[0x1];
    short wMana;                            // 0x22A
    short wLvlMana;                         // 0x22C
};
struct D2MonStatsTxt
{
    char unk0x00[0xBC];
    short wAiParam7;                        // 0xBC
    short wAiParam8;                        // 0xBE
};
struct D2AiControlStrc
{
    char unk0x00[0x44];
    int dwAiParam[3];                       // 0x44
};
struct AiParams
{
    D2AiControlStrc* control;            // 0x00
    char unk0x08[0x20];
    D2MonStatsTxt* pMonstatsTxt;            // 0x28
};
struct D2DataTablesStrc
{
    char unk0x000[0x1500];
    int* pLimit_1500;                       // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkill);   // 0x000000014006CD90
struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pUnit, Entry_140291B00* pSkill, int nFlags);   // 0x0000000140292180
int sub_0000000140489BB0(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pUnit, int nSkillId, AiParams* pParams);   // 0x0000000140489BB0

inline int SKILLS_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int bBonus)
{
    if (!pUnit || !pSkill)
        return 0;
    int nLevel = pSkill->nSkillLevel;
    if (bBonus && pSkill->nOwnerGUID == -1)
        nLevel += sub_0000000140292180(reinterpret_cast<Game_140291B00*>(pUnit), reinterpret_cast<Entry_140291B00*>(pSkill), 0);
    return SKILLS_CapSkillLevel(nLevel, DATATBLS_GetDataTables(pUnit->nItemsTxtVersion));
}

inline int SKILLS_GetSkillClass(unsigned char nVersion, int nSkillId)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->nGroup < 0)
        return 8;
    return pSkillsTxt->nGroup;
}

inline int SKILLS_GetManaCosts(unsigned char nVersion, int nSkillId, int nSkillLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(nVersion, nSkillId);
    D2_ASSERT(pSkillsTxt);
    const int nMana = ((pSkillsTxt->wMana + (nSkillLevel - 1) * pSkillsTxt->wLvlMana) << pSkillsTxt->nManaShift) >> 8;
    return nMana >= 0 ? nMana : 0;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    unsigned int nResult = 0;
    if (nMax > 0)
    {
        if ((nMax - 1) & nMax)
            nResult = SEED_RollRandomNumber(pSeed) % nMax;
        else
            nResult = SEED_RollRandomNumber(pSeed) & (nMax - 1);
    }
    return nResult;
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->pSeed;
}

__forceinline int AI_RollPercentage(D2UnitStrc* pUnit)
{
    return SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100;
}

// What a use of the skill costs and how readily the shadow uses it. The struct is inferred: the image works out the chance
// before it looks at the unit, as it does when both values come back together from one helper.
struct D2AiSkillCostStrc
{
    int nMana;
    int nChance;
};
inline D2AiSkillCostStrc AI_GetSkillCost(unsigned char nVersion, int nSkillId, int nSkillLevel)
{
    D2AiSkillCostStrc tCost;
    tCost.nMana = SKILLS_GetManaCosts(nVersion, nSkillId, nSkillLevel);
    tCost.nChance = 100 - 160 * tCost.nMana / 100;
    return tCost;
}

inline int D2_Clamp(int nValue, int nMin, int nMax)
{
    if (nValue > nMin)
    {
        if (nValue >= nMax)
            nValue = nMax;
    }
    else
        nValue = nMin;
    return nValue;
}

// Whether a shadow uses this skill of its owner's class now: the dearer the skill the less often, and each use fills up a measure
// that lowers the chance of the next.
// 0x0000000140489D80
int sub_0000000140489D80(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pOwner, D2SkillStrc* pSkill, int nSkillId, int nArg6, AiParams* pParams)
{
    if (!pSkill || !pOwner || !pParams || !pParams->control)
        return 0;
    D2AiControlStrc* control = pParams->control;
    if (SKILLS_GetSkillClass(pGame->nItemsTxtVersion, nSkillId) != pOwner->dwClassId)
        return 0;
    if (!sub_0000000140489BB0(pGame, pOwner, pUnit, nSkillId, pParams))
        return 0;
    const int nSkillLevel = SKILLS_GetSkillLevel(pUnit, pSkill, 1);
    if (nSkillId)
    {
        const D2AiSkillCostStrc tCost = AI_GetSkillCost(pGame->nItemsTxtVersion, nSkillId, nSkillLevel);
        if (AI_RollPercentage(pUnit) > tCost.nChance)
            return 0;
        if (control->dwAiParam[0] > pGame->dwGameFrame)
            return 0;
        const int nMin = D2_Clamp(pParams->pMonstatsTxt->wAiParam7, 1, 0x80);
        const int nMax = 32 * D2_Clamp(pParams->pMonstatsTxt->wAiParam8, 1, 0x100);
        int nPoints = control->dwAiParam[1];
        if (nPoints < nMin || nPoints > nMax)
        {
            control->dwAiParam[1] = nMin;
            nPoints = nMin;
        }
        const int nRoll = AI_RollPercentage(pUnit);
        if (SEED_RollLimitedRandomNumber(UNITS_GetSeed(pUnit), nPoints) > nRoll)
            return 0;
        control->dwAiParam[1] += tCost.nMana * (320 - control->dwAiParam[2]) / (control->dwAiParam[2] + 100);
    }
    return 1;
}
