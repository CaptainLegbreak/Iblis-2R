// 0x0000000140558EE0  Source/D2Game/Skills/SkillAma.cpp
// iblis: std:c++17
// Server skill start function 8 (Iblis-Codex SKILLS_SrvSt08_Strafe): stores the number of shots Strafe will fire
// (between the skill's third and first calcs, by the targets in range) and the first target's type and id in the
// used skill, then spends the ammunition. Body adapted from Iblis-Codex; D2R adds the assert.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x84];
    int dwAuraRangeCalc;                             // +0x84
    char _unk0x88[0x108];
    int dwCalc[4];                                   // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    unsigned int nParam4;                            // +0x30
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_0000000140434D10(D2UnitStrc*);   // 0x0000000140434D10
void sub_000000014042BDE0(D2GameStrc*, D2UnitStrc*);   // 0x000000014042BDE0
void sub_000000014042BCB0(D2GameStrc*, D2UnitStrc*);   // 0x000000014042BCB0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
int sub_0000000140433300(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags);   // 0x0000000140433300
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void sub_0000000140439320(D2GameStrc* pGame, D2UnitStrc* pUnit, int nArg);   // 0x0000000140439320

// 0x0000000140558EE0
int SKILLS_SrvSt08_Strafe(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 237 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
    {
        return 0;
    }

    if (!sub_0000000140434D10(pUnit))
    {
        sub_000000014042BDE0(pGame, pUnit);
        sub_000000014042BCB0(pGame, pUnit);
        return 0;
    }

    const int nAuraRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nTargetCount = 0;
    if (!pTarget)
    {
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 3, -1, &nTargetCount);
    }
    else
    {
        nTargetCount = sub_0000000140433300(pGame, pUnit, 0, 0, nAuraRange, 3);
    }

    int nDesiredShots = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[2], nSkillId, nSkillLevel);
    int nShotsRemaining = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc[0], nSkillId, nSkillLevel);
    if (nDesiredShots > nShotsRemaining)
    {
        nDesiredShots = nShotsRemaining;
    }

    nTargetCount = nTargetCount > nDesiredShots ? nTargetCount : nDesiredShots;
    nTargetCount = nTargetCount < nShotsRemaining ? nTargetCount : nShotsRemaining;
    pSkill->nParam1 = nTargetCount;
    if (pTarget)
    {
        pSkill->nParam3 = UNITS_GetUnitType(pTarget);
#line 274 "D2Game\\src\\Skills\\SkillAma.cpp"
        pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    }
    else
    {
        pSkill->nParam3 = 1;
        pSkill->nParam4 = 0xFFFFFFFF;
    }

    sub_0000000140439320(pGame, pUnit, 0);
    return 1;
}
