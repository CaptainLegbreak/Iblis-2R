// 0x0000000140567740  D2Game\src\Skills\SkillBar.cpp
// D2R-only skill do (Colossal Ancients): rolls calc2 percent ("Escalation 1 Skill Success" in the roll log); on
// success casts the skill from calc5 at the level from calc1 through 0x14056B020. Then runs the Whirlwind-style do
// 0x140568F40.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2SkillsTxt
{
    unsigned char pad0x000[0x194];
    int dwCalc194;                                       // +0x194
    int nConsumeChargeCalc;                                       // +0x198
    unsigned char pad0x19C[0x1A0 - 0x19C];
    int dwCalc1A0;                                       // +0x1A0
    int dwCalc1A4;                                       // +0x1A4
};

struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                           // +0x00
};

struct D2DataTablesStrc
{
    unsigned char pad0x00[0x11B8];
    unsigned long long nSkillRecords;          // +0x11B8
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
// iblis: differs its definition (0x140300A90, submitted) takes the data flag as unsigned char (it zero-extends cl); unsigned int makes callers zero-extend again (MATCHING_LESSONS)
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
void sub_000000014056B020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014056B020
struct D2UnitStrc;
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SeedStrc* sub_000000014034A1E0_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void sub_0000000140428AB0_LogRoll(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const char* szName, int nRoll, const char* szOperator, int nChance, bool bSuccess);   // 0x0000000140428AB0
int sub_0000000140568F40(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140568F40

static __forceinline unsigned int RollPercentage(D2SeedStrc* pSeed)
{
    const unsigned long long nSeed = pSeed->nHighSeed + 0x6ac690c5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed) % 100;
}

// 0x0000000140567740
int sub_0000000140567740(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
    if (pSkillsTxtRecord && pSkill)
    {
        const int nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->nConsumeChargeCalc, nSkillId, nSkillLevel);
        const int nRoll = RollPercentage(sub_000000014034A1E0_GetSeed(pUnit));
        sub_0000000140428AB0_LogRoll(pGame, pUnit, nullptr, "Escalation 1 Skill Success", nRoll, "<", nChance, nRoll < nChance);
        if (nRoll < nChance)
        {
            const int nFollowUpSkill = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc1A4, nSkillId, nSkillLevel);
            const int nFollowUpLevel = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc194, nSkillId, nSkillLevel);
            sub_000000014056B020(pGame, pUnit, nFollowUpSkill, nFollowUpLevel);
        }
    }

    return sub_0000000140568F40(pGame, pUnit, nSkillId, nSkillLevel);
}
