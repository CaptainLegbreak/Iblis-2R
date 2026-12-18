struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int n24;                                         // +0x24
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40

// 0x00000001402AFB10
int sub_00000001402AFB10(D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    pSkill->n24 = 0;
    return 1;
}
