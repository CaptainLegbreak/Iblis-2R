struct D2GameStrc;
struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x24];
    int n24;                                         // +0x24
    int n28;                                         // +0x28
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40

// 0x0000000140569C30
int sub_0000000140569C30(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit);
    if (!pSkill)
    {
        return 0;
    }

    pSkill->n24 = 0;
    pSkill->n28 = 0;
    return 1;
}
