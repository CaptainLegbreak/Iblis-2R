// 0x00000001405582A0  D2Game\src\Skills\SkillAma.cpp
// Adapted from Iblis-Codex SKILLS_SrvSt37_Zeal_Fury_BloodLordFrenzy (1.14d 0x005DAF40). D2R asserts the used skill,
// returns 1 with no target, and stores the params in the skill directly.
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
    int dwCalc;                                      // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
    char _unk0x28[0x4];
    int nParam3;                                     // +0x2C
    int nParam4;                                     // +0x30
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001402153E0(D2UnitStrc* pUnit);   // 0x00000001402153E0
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048FE20
D2UnitStrc* sub_00000001404331D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, int nFlags, int nMonsterId, void* pCallback);   // 0x00000001404331D0
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330

// 0x00000001405582A0
int sub_00000001405582A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 0;
    }

    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
#line 373 "D2Game\\src\\Skills\\SkillAma.cpp"
        D2_ASSERT(pSkill);
        return 0;
    }

    const int nAuraRange = sub_00000001402153E0(pUnit);
    D2UnitStrc* pTarget = SKILLS_GetTargetUnit(pGame, pUnit);
    if (!pTarget)
    {
        pTarget = sub_00000001404331D0(pGame, pUnit, 0, 0, nAuraRange, 0x20003, -1, nullptr);
        if (!pTarget)
        {
            pSkill->nParam1 = 0;
            return 1;
        }
    }

    pSkill->nParam1 = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc, nSkillId, nSkillLevel);
    pSkill->nParam3 = UNITS_GetUnitType(pTarget);
#line 396 "D2Game\\src\\Skills\\SkillAma.cpp"
    pSkill->nParam4 = UNITS_GetUnitId(pTarget, __FILE__, __LINE__);
    return 1;
}
