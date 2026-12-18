// 0x0000000140585CF0  Source/D2Game/Skills/SkillEMonst.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo127_SuckBlood (1.14d, Source/D2Game/SKILLS/SkillDruid_005D1080.cpp) and D2MOO
// (MIT): on a hit, heals the attacker (a minion's owner, or the minion itself without one) by the skill's first
// calc percent of the damage dealt, between 1 and its maximum life. The ratio helper is 1.14d's DATATBLS_ApplyRatio.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc[4];                                   // +0x190
};

struct D2DamageStrc
{
    char _unk0x00[0x4];
    unsigned short wResultFlags;                     // +0x04
    char _unk0x06[0x12];
    int nTickCount;                                  // +0x18
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
D2DamageStrc* sub_000000014044D660(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014044D660
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
D2UnitStrc* AIGENERAL_GetAiOwner(D2UnitStrc* pUnit);   // 0x00000001404A53C0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0

static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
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

// The file's min/max are macros: the second operand is evaluated twice (two stat reads below).
#define D2_MIN(a, b) ((a) < (b) ? (a) : (b))
#define D2_MAX(a, b) ((a) < (b) ? (b) : (a))

// 0x0000000140585CF0
int SKILLS_SrvDo127_SuckBlood(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    UNITS_SetUnitFlag40(pUnit, 1);
    D2DamageStrc* pDamage = sub_000000014044D660(pUnit, pTarget);
    if (!pDamage)
    {
        return 0;
    }

    if (pDamage->wResultFlags & 1)
    {
        D2UnitStrc* pOwner = nullptr;
        if (UNITS_GetUnitType(pUnit) == 1)
        {
            pOwner = AIGENERAL_GetAiOwner(pUnit);
            if (!pOwner)
            {
                pOwner = pUnit;
            }
        }

        int nLife = STATLIST_UnitGetStatValue(pOwner, 6, 0);
        const int nMaxLife = STATLIST_GetMaxLifeFromUnit(pOwner);
        const int nAmount = D2_MIN(pDamage->nTickCount, STATLIST_UnitGetStatValue(pTarget, 6, 0));
        nLife += DATATBLS_ApplyRatio(nAmount, sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel), 100);
        STATLIST_SetUnitStat(pOwner, 6, D2_MIN(D2_MAX(nLife, 1), nMaxLife), 0);
    }

    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
