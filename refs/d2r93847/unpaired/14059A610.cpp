struct D2GameStrc;
struct D2UnitStrc;
struct ColossalRecord
{
    char pad[0x94];
    short range;
    char pad2[4];
    short attackChance;
    char pad3[4];
    short tacticChance;
    char pad4[4];
    unsigned char tactic;
};
struct AiTickParam
{
    char pad[0x28];
    ColossalRecord* record;
};
struct D2SeedStrc
{
    unsigned low;
    unsigned high;
};
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc*); // 0x000000014034A1E0
int sub_000000014059C380(D2UnitStrc*, D2UnitStrc*); // 0x000000014059C380
D2UnitStrc* sub_00000001405CAED0(D2GameStrc*, D2UnitStrc*, int*, int*, D2UnitStrc*, int (*)(D2UnitStrc*, D2UnitStrc*)); // 0x00000001405CAED0
int sub_0000000140348650(D2UnitStrc*, D2UnitStrc*, int, int); // 0x0000000140348650
int DRLG_UnitEdgeDistance(D2UnitStrc*, D2UnitStrc*); // 0x0000000140324FC0
void AITACTICS_Idle(D2GameStrc*, D2UnitStrc*, int); // 0x00000001404A6D10
void sub_00000001404A6E50(D2GameStrc*, D2UnitStrc*, int); // 0x00000001404A6E50
int sub_00000001404A7DF0(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, unsigned char, int); // 0x00000001404A7DF0
int sub_00000001404A78E0(D2GameStrc*, D2UnitStrc*, int, D2UnitStrc*); // 0x00000001404A78E0
int sub_00000001404A8700(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, unsigned char); // 0x00000001404A8700

static unsigned RollPercent(D2SeedStrc* seed)
{
    const unsigned long long value = 0x6AC690C5ull * seed->low + seed->high;
    seed->low = static_cast<unsigned>(value);
    seed->high = static_cast<unsigned>(value >> 32);
    return static_cast<unsigned>(value) % 100;
}

// 0x000000014059A610
void sub_000000014059A610(D2GameStrc* game, D2UnitStrc* unit, const AiTickParam* ai)
{
    const auto* record = ai->record;
    auto* seed = sub_000000014034A1E0(unit);
    int first;
    int second;
    auto* target = sub_00000001405CAED0(game, unit, &first, &second, nullptr, sub_000000014059C380);
    if (!target)
    {
        AITACTICS_Idle(game, unit, 25);
        return;
    }
    const int inMelee = sub_0000000140348650(unit, target, 0, 0);
    const int distance = DRLG_UnitEdgeDistance(unit, target);
    if (inMelee && static_cast<int>(RollPercent(seed)) < record->tacticChance
        && sub_00000001404A7DF0(game, unit, target, record->tactic, 1))
    {
        sub_00000001404A6E50(game, unit, 25);
        return;
    }
    if (distance < record->range && static_cast<int>(RollPercent(seed)) < record->attackChance
        && sub_00000001404A78E0(game, unit, 4, target))
        return;
    if (distance >= record->range
        && sub_00000001404A8700(game, unit, target, static_cast<unsigned char>(distance - record->range)))
        return;
    AITACTICS_Idle(game, unit, 10);
}
