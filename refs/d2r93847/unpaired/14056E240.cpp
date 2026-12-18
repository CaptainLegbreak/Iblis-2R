// 0x000000014056E240  (D2R)
// Adapted from Iblis-Codex SKILLS_SrvDo143_FistsOfFire_RoyalStrike_ProgressiveFn (1.14d 0x005D4F40, SkillAss.cpp). D2R's
// curving-missile ring helper (0x1405731B0) takes the seed third and the missile fourth.
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    int dwAuraRangeCalc;                             // +0x84
};

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_0000000140571700(D2UnitStrc* pUnit, int nSkillId);   // 0x0000000140571700
int D2GAME_GetXAndYFromTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140432B70
int sub_0000000140571590(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140571590
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
void sub_00000001405731B0(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nSeed, int nMissileId, int nX, int nY, int nSkillId, int nSkillLevel, int nAuraRange);   // 0x00000001405731B0

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;
    return (unsigned int)lSeed;
}

// 0x000000014056E240
int sub_000000014056E240(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned int nLowSeed = SEED_RollRandomNumber(UNITS_GetSeed(pUnit));
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    const int nMissileId = sub_0000000140571700(pUnit, nSkillId);
    if (nMissileId <= 0)
    {
        return 0;
    }

    int nX;
    int nY;
    if (!D2GAME_GetXAndYFromTargetUnit(pGame, pUnit, &nX, &nY))
    {
        return 0;
    }

    int nAuraRange = sub_0000000140571590(pGame, pUnit, nSkillId, nSkillLevel);
    if (!nAuraRange)
    {
        nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    }

    sub_00000001405731B0(pGame, pUnit, nLowSeed, nMissileId, nX, nY, nSkillId, nSkillLevel, nAuraRange);
    return 1;
}
