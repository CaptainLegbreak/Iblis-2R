struct D2GameStrc
{
    char pad[0x1A670];
    bool pending;
};
struct D2SkillStrc
{
    char pad[0x34];
    unsigned char quantity;
};
struct ColossalMonsterRecord
{
    char pad0[0xB0];
    short countPerCast;
    short maxCount;
    char pad1[0x1C6-0xB4];
    short skillId;
    char pad2[0x1D5-0x1C8];
    unsigned char skillMode;
};
struct ColossalMonsterData { ColossalMonsterRecord* record; };
struct D2UnitStrc { char pad[0x10]; ColossalMonsterData* monster; };
int sub_000000014059C550(D2GameStrc*); // 0x000000014059C550
D2SkillStrc* sub_000000014033DD40(D2UnitStrc*, int, int); // 0x000000014033DD40
int AI_MonsterHasConfiguredSkill(D2UnitStrc*, int); // 0x0000000140596CA0
void AITACTICS_Idle(D2GameStrc*, D2UnitStrc*, int); // 0x00000001404A6D10
int sub_00000001404A7BC0(D2GameStrc*, D2UnitStrc*, int, int, D2UnitStrc*, int, int, bool); // 0x00000001404A7BC0
void sub_000000014059C5E0(D2GameStrc*, D2UnitStrc*, int); // 0x000000014059C5E0

// 0x000000014059C770
bool sub_000000014059C770(D2GameStrc* game, D2UnitStrc* unit)
{
    if (!unit)
        return false;
    const auto* record = unit->monster->record;
    const int countPerCast = record->countPerCast;
    const int maxCount = record->maxCount;
    const int count = sub_000000014059C550(game);
    const int skillId = record->skillId;
    auto* skill = sub_000000014033DD40(unit, skillId, 0);
    if (!skill || !AI_MonsterHasConfiguredSkill(unit, skillId))
        return false;
    const int remaining = maxCount - count;
    const int proposed = remaining < countPerCast ? remaining : countPerCast;
    const int quantity = proposed >= 0 ? proposed : 0;
    if (!quantity)
    {
        game->pending = false;
        AITACTICS_Idle(game, unit, 25);
        return true;
    }
    skill->quantity = static_cast<unsigned char>(quantity);
    if (!sub_00000001404A7BC0(game, unit, record->skillMode, record->skillId, nullptr, 0, 0, false))
        return false;
    sub_000000014059C5E0(game, unit, quantity);
    game->pending = false;
    return true;
}
