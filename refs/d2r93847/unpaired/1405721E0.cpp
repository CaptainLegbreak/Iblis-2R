// 0x00000001405721E0  Source/D2Game/Skills/SkillAss.cpp
// D2R-only server start function 66 (skills.txt srvstfunc), used by Blood Oath: stores the skill's first calc,
// evaluated at the current level, in the used skill (+0x24).

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
};

struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int dwCalc1;                                     // +0x190
};

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int n24;                                         // +0x24
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160

// 0x00000001405721E0
int sub_00000001405721E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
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

    pSkill->n24 = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwCalc1, nSkillId, nSkillLevel);
    return 1;
}
