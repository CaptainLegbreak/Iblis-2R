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

struct AiContext {
    unsigned char reserved[32];
    int distance;
    int flags;
};
D2UnitStrc* sub_0000000140415470(D2GameStrc*, D2UnitStrc*, int*, int*); // 0x140415470
void sub_000000014042C5B0(D2GameStrc*, D2UnitStrc*, int); // 0x14042C5B0

// 0x140483A10
void sub_0000000140483A10(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    {
        int distance = context->distance;
        int flags = context->flags;
        D2UnitStrc* target = sub_0000000140415470(game, unit, &distance, &flags);
        if (target && distance < 25) {
            ModeChange change;
            sub_00000001403E5120(unit, 4, &change);
            change.unit = target;
            sub_00000001403E4A40(game, &change, 1);
            return;
        }
    }
    sub_000000014042C5B0(game, unit, 50);
}
