struct D2GameStrc { char pad[0x106]; unsigned char table; };
struct D2UnitStrc;
struct D2SkillsTxt;
D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char, int); // 0x0000000140097790
bool ValidateBindDemonTargetRuntime(D2UnitStrc*, D2UnitStrc*, D2SkillsTxt*);
void sub_000000014051EF90(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int, bool); // 0x000000014051EF90
// 0x000000014051E0F0
void sub_000000014051E0F0(D2GameStrc* game, D2UnitStrc* caster, D2UnitStrc* target, int skillId, int a, int b, bool c)
{
    D2SkillsTxt* record = SKILLS_GetSkillsTxtRecord(game->table, skillId);
    if (ValidateBindDemonTargetRuntime(caster, target, record))
        sub_000000014051EF90(game, caster, target, skillId, a, b, c);
}
