struct D2GameStrc;
struct MonsterAI {
    unsigned char reserved[56];
    unsigned short flags;
    unsigned char padding[38];
    D2GameStrc* game;
    int targetId;
    int targetType;
};
struct MonsterData {
    unsigned char reserved[48];
    MonsterAI* ai;
};
struct D2UnitStrc {
    int type, classId, id, mode;
    MonsterData* monster;
};
struct ModeChange {
    void* reserved0;
    void* reserved1;
    D2UnitStrc* unit;
    int x, y;
    void* extra1;
    void* extra2;
};
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*); // 0x14038CB80
void sub_000000014038C4A0(D2GameStrc*, ModeChange*, int); // 0x14038C4A0

void sub_00000001402EF1F0(D2UnitStrc*); // 0x1402EF1F0

// 0x1403DC8E0
void sub_00000001403DC8E0(D2UnitStrc* unit, D2GameStrc* game)
{
    sub_00000001402EF1F0(unit);
    if (!unit)
        return;
    if (unit->type == 1) {
        MonsterAI* ai = unit->monster ? unit->monster->ai : nullptr;
        ai->flags &= ~3;
        ai->targetId = -1;
        ai->targetType = 1;
        ai->game = game;
    }
    if (unit->mode) {
        ModeChange change;
        sub_000000014038CB80(unit, 0, &change);
        sub_000000014038C4A0(game, &change, 1);
    }
}
