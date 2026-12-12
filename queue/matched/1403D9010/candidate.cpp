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
    unsigned char reserved[56];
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
void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*); // 0x1403E5120
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x1403E4A40

void sub_0000000140339C50(D2UnitStrc*); // 0x140339C50

// 0x1403D9010
void sub_00000001403D9010(D2UnitStrc* unit, D2GameStrc* game)
{
    sub_0000000140339C50(unit);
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
        sub_00000001403E5120(unit, 0, &change);
        sub_00000001403E4A40(game, &change, 1);
    }
}
