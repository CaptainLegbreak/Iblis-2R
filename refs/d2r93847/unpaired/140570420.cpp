// 0x0000000140570420  Source/D2Game/Skills/SkillAss.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo042_DragonTalon (1.14d, Source/D2Game/SKILLS/SkillAss.cpp) and D2MOO (MIT):
// one kick of the series. The last kick rolls the knockback chance from the calc that fits the target (player or
// hireling, boss, type flag 8); earlier kicks rewind the animation. D2R counts the kicks before it looks for the
// target.
struct D2UnitStrc;
struct D2MonStatsTxt;
struct D2DamageStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc[4];                                   // +0x190
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
void UNITS_SetUnitFlag40(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E790
void D2GAME_SKILLS_RewindSkillEx(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFlags);   // 0x00000001404914E0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
unsigned int MONSTERS_GetHirelingAct(D2UnitStrc* pUnit);   // 0x00000001403AF240
int MONSTERS_GetBossFlag(const D2MonStatsTxt* pRecord, D2UnitStrc* pUnit);   // 0x00000001403AEFF0
bool sub_000000014038E870_CheckTypeFlag(D2UnitStrc* pUnit, unsigned short nFlag);   // 0x000000014038E870
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void sub_0000000140572EB0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, const D2SkillsTxt* pSkillsTxtRecord, int nSkillId, int nSkillLevel, int bKnockback);   // 0x0000000140572EB0
D2DamageStrc* sub_000000014044D660(D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x000000014044D660
void sub_000000014056C3E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, D2DamageStrc* pDamage);   // 0x000000014056C3E0
void sub_000000014044B2B0(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nArg28, bool bArg20);   // 0x000000014044B2B0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x0000000140570420
int SKILLS_SrvDo042_DragonTalon(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    --pSkill->nParam1;
    if (pSkill->nParam1 < 0)
    {
        UNITS_SetUnitFlag40(pUnit, 1);
        return 0;
    }

    if (pSkill->nParam1 > 0)
    {
        UNITS_SetUnitFlag40(pUnit, 0);
        D2GAME_SKILLS_RewindSkillEx(pGame, pUnit, 0);
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        return 0;
    }

    int bKnockback = 0;
    if (pSkill->nParam1 <= 0)
    {
        int nChance = 100;
        const int nTargetLevel = STATLIST_UnitGetStatValue(pTarget, 12, 0);
        int nLevel = nTargetLevel - STATLIST_UnitGetStatValue(pTarget, 12, 0) + nSkillLevel;
        nLevel = nLevel > 1 ? nLevel : 1;
        nLevel = nLevel < nSkillLevel ? nLevel : nSkillLevel;
        if (UNITS_GetUnitType(pTarget) == 0 || MONSTERS_GetHirelingAct(pTarget))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[3], nSkillId, nLevel);
        }
        else if (MONSTERS_GetBossFlag(nullptr, pTarget))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nLevel);
        }
        else if (sub_000000014038E870_CheckTypeFlag(pTarget, 8))
        {
            nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[1], nSkillId, nLevel);
        }

        if (nChance > 0 && static_cast<int>(SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) % 100) < nChance)
        {
            bKnockback = 1;
        }

        UNITS_SetUnitFlag40(pUnit, 1);
    }

    sub_0000000140572EB0(pGame, pUnit, pTarget, pSkillsTxtRecord, nSkillId, nSkillLevel, bKnockback);
    sub_000000014056C3E0(pGame, pUnit, nSkillId, sub_000000014044D660(pUnit, pTarget));
    sub_000000014044B2B0(pGame, pUnit, pTarget, 0, true);
    return 1;
}
