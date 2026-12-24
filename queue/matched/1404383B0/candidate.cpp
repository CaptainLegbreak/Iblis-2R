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

struct AiContext {
    unsigned char reserved[32];
    int distance;
    int flags;
};
D2UnitStrc* sub_00000001403BCF90(D2GameStrc*, D2UnitStrc*, int*, int*); // 0x1403BCF90
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int); // 0x1403D47E0

// 0x1404383B0
void sub_00000001404383B0(D2GameStrc* game, D2UnitStrc* unit, AiContext* context)
{
    {
        int distance = context->distance;
        int flags = context->flags;
        D2UnitStrc* target = sub_00000001403BCF90(game, unit, &distance, &flags);
        if (target && distance < 25) {
            ModeChange change;
            sub_000000014038CB80(unit, 4, &change);
            change.unit = target;
            sub_000000014038C4A0(game, &change, 1);
            return;
        }
    }
    sub_00000001403D47E0(game, unit, 50);
}
