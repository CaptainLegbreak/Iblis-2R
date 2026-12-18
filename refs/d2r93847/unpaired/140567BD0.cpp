// 0x0000000140567BD0  Source/D2Game/Skills/SkillBar.cpp
// Adapted from Iblis-Codex's SKILLS_SrvDoStageRoll (1.14d, Source/D2Game/Skills/SkillBar.cpp); D2R hands the
// treasure roll to 0x14056AE90 and the drop to 0x140436340.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc[4];                                   // +0x190
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* game, D2UnitStrc* unit);   // 0x000000014048FE20
int SKILLS_IsFindItemCorpse(D2UnitStrc* pUnit);   // 0x000000014033A510
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void UNITROOM_RefreshUnit(D2UnitStrc* pUnit);   // 0x000000014038EBF0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
int sub_000000014056AE90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x000000014056AE90
void sub_0000000140436340(D2GameStrc* pGame, D2UnitStrc* pTarget, int nTreasure, int nArg);   // 0x0000000140436340

// 0x0000000140567BD0
int SKILLS_SrvDoStageRoll(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget || !SKILLS_IsFindItemCorpse(pTarget) || STATES_CheckState(pTarget, 118))
    {
        return 0;
    }

    STATES_ToggleState(pTarget, 118, 1);
    UNITROOM_RefreshUnit(pTarget);

    const int nChance = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (SEED_RollLimitedRandomNumber(sub_000000014034A1E0(pUnit), 100) < nChance)
    {
        const int nTreasure = sub_000000014056AE90(pGame, pUnit, nSkillId, nSkillLevel);
#line 333 "D2Game\\src\\Skills\\SkillBar.cpp"
        D2_ASSERT(nTreasure);
        sub_0000000140436340(pGame, pTarget, nTreasure, 2);
    }

    return 1;
}
