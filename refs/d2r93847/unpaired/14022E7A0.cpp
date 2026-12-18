// Sets the byte at +0x34 (quantity) of the unit's used skill, when it has one.

struct D2UnitStrc;

struct D2SkillStrc
{
    char _unk0x00[0x34];
    unsigned char quantity;                          // +0x34
};

D2SkillStrc* UNITS_GetUsedSkill(D2UnitStrc* pUnit);   // 0x000000014034BA40

// 0x000000014022E7A0
void sub_000000014022E7A0(D2UnitStrc* pUnit)
{
    if (D2SkillStrc* pSkill = UNITS_GetUsedSkill(pUnit))
    {
        pSkill->quantity = 1;
    }
}
