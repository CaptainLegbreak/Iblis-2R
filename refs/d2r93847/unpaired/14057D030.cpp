// 0x000000014057D030  D2Game\src\Skills\SkillMonst.cpp
// D2R-only monster skill do (Colossal Ancients): heals the caster by the skill's life-percent calc (+0x190) of its
// maximum life: life becomes at least that amount (at least 1), never above the maximum. The ratio helper is
// 1.14d's MONSTERUNIQUE_CalculatePercentage (D2MOO, MIT) inlined, and the clamps are macros that evaluate it again.
#include "D2Assert.h"

#define D2_MAX(a, b) ((a) > (b) ? (a) : (b))
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))

struct D2UnitStrc;
struct D2SkillStrc;

struct D2GameStrc
{
    unsigned char pad0000[0x106];
    unsigned char nDataSet;                            // +0x106
};

struct D2SkillsTxt
{
    unsigned char pad0x000[0x190];
    int dwCalc190;                                     // +0x190
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
void sub_000000014034E790(D2UnitStrc* pUnit, int bOn);   // 0x000000014034E790
D2SkillStrc* sub_000000014033DD40_GetSkill(D2UnitStrc* pUnit, int nSkillId, int nUnused);   // 0x000000014033DD40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel); // 0x00000001403B5160
int sub_00000001402F4D20(D2UnitStrc* pUnit); // 0x00000001402F4D20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer); // 0x00000001402F5020
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer); // 0x00000001402F7D10

static __forceinline int ApplyDamageRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// 0x000000014057D030
int sub_000000014057D030(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
        return 0;

    sub_000000014034E790(pUnit, 1);
    D2SkillStrc* pSkill = sub_000000014033DD40_GetSkill(pUnit, nSkillId, 0);
#line 1402 "D2Game\\src\\Skills\\SkillMonst.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
        return 0;

    const int nPercent = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc190, nSkillId, nSkillLevel);
    const int nMaxLife = sub_00000001402F4D20(pUnit);
    const int nLife = STATLIST_UnitGetStatValue(pUnit, 6, 0);
    const int nHeal = D2_MIN(D2_MAX(ApplyDamageRatio(nMaxLife, nPercent, 100), 1), nMaxLife);
    STATLIST_SetUnitStat(pUnit, 6, D2_MIN(D2_MAX(nLife, nHeal), nMaxLife), 0);
    return 1;
}
