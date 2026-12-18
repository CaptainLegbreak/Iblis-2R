// 0x00000001405583D0  Source/D2Game/Skills/SkillAma.cpp
// iblis: std:c++17
// Server skill start function 9 (Iblis-Codex SKILLS_SrvSt09_Fend): stores the number of targets Fend will strike
// (the skill's first calc at most), and the first target's type and id, in the used skill. Body adapted from
// Iblis-Codex; D2R adds the assert and the "amazon fends" debug message.
#include "D2Assert.h"

struct D2UnitStrc;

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

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    int nParam2;                                     // +0x28
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

extern int g_0000000142AA6A38;   // 0x0000000142AA6A38

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_0000000140083940(char* szDest, const char* szFormat, ...);   // 0x0000000140083940
void sub_00000001404F21E0(D2GameStrc* pGame, const char* szMessage, int nArg);   // 0x00000001404F21E0
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
int sub_0000000140433300(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags);   // 0x0000000140433300
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330

// 0x00000001405583D0
int SKILLS_SrvSt09_Fend(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxt)
        return 0;

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
#line 302 "D2Game\\src\\Skills\\SkillAma.cpp"
    D2_ASSERT(pSkill);
    if (!pSkill)
        return 0;

    if (g_0000000142AA6A38)
    {
        char szMessage[256];
        sub_0000000140083940(szMessage, "amazon fends");
        if (g_0000000142AA6A38 < 3)
        {
            sub_00000001404F21E0(pGame, szMessage, 4);
        }
    }

    int nRange = sub_00000001402153E0(pUnit);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    int nTargets = 0;
    if (!pTarget)
    {
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nRange, 0x20003, -1, &nTargets);
        if (!pTarget)
        {
            pSkill->nParam1 = 0;
            return 1;
        }
    }
    else
        nTargets = sub_0000000140433300(pGame, pUnit, 0, 0, nRange, 0x20003);

    int nMaxTargets = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxt->dwCalc[0], nSkillId, nSkillLevel);
    nTargets = nTargets < nMaxTargets ? nTargets : nMaxTargets;
    pSkill->nParam1 = nTargets;
    pSkill->nParam3 = UNITS_GetUnitType(pTarget);
#line 353 "D2Game\\src\\Skills\\SkillAma.cpp"
    pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    return 1;
}
