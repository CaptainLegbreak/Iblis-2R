struct D2GameStrc {
    unsigned char reserved[368];
    int frame;
};
struct UnitEvent {
    unsigned char type;
    int frame;
    unsigned char reserved[48];
    UnitEvent* next;
};
struct D2UnitStrc {
    int type, classId, id, mode;
    unsigned char reserved[312];
    UnitEvent* events;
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

struct AiState {
    unsigned char reserved[68];
    int deadline;
};
struct AiContext {
    AiState* state;
};
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x1403D47E0

// 0x14045EB00
void sub_000000014045EB00(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    if (context->state->deadline < game->frame) {
        ModeChange change;
        sub_000000014038CB80(unit, 0, &change);
        change.x = 0;
        change.y = 0;
        sub_000000014038C4A0(game, &change, 1);
        return;
    }
    sub_00000001403D47E0(game, unit, 15);
}
