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
void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*); // 0x1403E5120
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x1403E4A40

struct AiState {
    unsigned char reserved[68];
    int deadline;
};
struct AiContext {
    AiState* state;
};
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x14042C5B0

// 0x1404AA3E0
void sub_00000001404AA3E0(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    if (context->state->deadline < game->frame) {
        ModeChange change;
        sub_00000001403E5120(unit, 0, &change);
        change.x = 0;
        change.y = 0;
        sub_00000001403E4A40(game, &change, 1);
        return;
    }
    sub_000000014042C5B0(game, unit, 15);
}
