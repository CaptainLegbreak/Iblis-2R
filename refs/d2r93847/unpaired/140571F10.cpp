// 0x0000000140571F10  D2Game\src\Skills\SkillAss.cpp  (D2R)
// A skill start function that clears the used skill's first parameter (+0x24) and succeeds; no skill, no start.
struct D2GameStrc;
struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                                     // +0x24
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40

// 0x0000000140571F10
int sub_0000000140571F10(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    pSkill->nParam1 = 0;
    return 1;
}
