struct D2GameStrc;
struct D2UnitStrc;
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
int UNITS_GetUnitType(D2UnitStrc*); // 0x000000014034B9D0
int sub_000000014055DA50(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, bool); // 0x000000014055DA50
// 0x00000001405241E0
int sub_00000001405241E0(D2GameStrc* game, D2UnitStrc* caster, int skillId, int level)
{
    D2UnitStrc* target = SKILLS_GetTargetUnit(game, caster);
    if (target && UNITS_GetUnitType(target) == 1)
        return sub_000000014055DA50(game, caster, target, skillId, level, true);
    return 0;
}
