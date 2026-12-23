struct D2GameStrc {
    unsigned char reserved[368];
    unsigned int frame;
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
void EVENT_SetEvent(D2GameStrc*, D2UnitStrc*, int, unsigned int, int, int, int); // 0x140336780

void sub_0000000140335020(D2GameStrc*, UnitEvent*); // 0x140335020

struct ModeChange {
    void* reserved0;
    void* reserved1;
    D2UnitStrc* unit;
    void* extra0;
    void* extra1;
    void* extra2;
};
void sub_00000001403E5120(D2UnitStrc*, int, ModeChange*); // 0x1403E5120
void sub_00000001403E4A40(D2GameStrc*, ModeChange*, int); // 0x1403E4A40

// 0x14042C5B0
void sub_000000014042C5B0(D2GameStrc* game, D2UnitStrc* unit, int delay)
{
    if (!delay)
        delay = 1;
    if (!unit || unit->mode != 1) {
        ModeChange change;
        sub_00000001403E5120(unit, 1, &change);
        change.unit = unit;
        sub_00000001403E4A40(game, &change, 1);
    }
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2)
                sub_0000000140335020(game, event);
        }
    }
    EVENT_SetEvent(game, unit, 2, game->frame + delay, 0, 0, 0);
}
