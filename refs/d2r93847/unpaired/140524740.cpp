struct D2UnitStrc;
struct D2GameStrc { char pad[0x106]; unsigned char table; };
struct D2SkillsTxt { char pad[0x112]; signed char selection; };
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
int sub_00000001402B4420(unsigned char); // 0x00000001402B4420
int UNITS_GetUnitId(D2UnitStrc*, const char*, int); // 0x000000014034A330
D2UnitStrc* SKILLS_GetTargetUnit(D2GameStrc*, D2UnitStrc*); // 0x000000014048FE20
int sub_00000001404FF3B0(D2UnitStrc*, int); // 0x00000001404FF3B0
bool sub_00000001404FF8C0(D2UnitStrc*, int, int, bool); // 0x00000001404FF8C0

// 0x0000000140524740
int sub_0000000140524740(D2GameStrc* game, D2UnitStrc* caster, int id, int level)
{
    D2SkillsTxt* record = SKILLS_GetSkillsTxtRecord(game->table, id);
    if (!record) return 0;
    D2UnitStrc* target = SKILLS_GetTargetUnit(game, caster);
    if (!target) return 0;
    if (record->selection > 0 && record->selection < sub_00000001402B4420(game->table))
    {
        if (!sub_00000001404FF8C0(caster, UNITS_GetUnitId(target, "D2Game\\src\\Skills\\SkillWar.cpp",1288), record->selection, true)) return 0;
    }
    else
    {
        int selection = sub_00000001404FF3B0(caster, UNITS_GetUnitId(target, "D2Game\\src\\Skills\\SkillWar.cpp",1296));
        if (selection <= 0 || selection >= sub_00000001402B4420(game->table)) return 0;
    }
    return 1;
}
