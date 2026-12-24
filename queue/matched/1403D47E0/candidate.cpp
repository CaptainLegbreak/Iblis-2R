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
void EVENT_SetEvent(D2GameStrc*, D2UnitStrc*, int, unsigned int, int, int, int); // 0x1402EC310

void sub_00000001402EB5B0(D2GameStrc*, UnitEvent*); // 0x1402EB5B0

struct ModeChange {
    void* reserved0;
    void* reserved1;
    D2UnitStrc* unit;
    void* extra0;
    void* extra1;
    void* extra2;
};
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*); // 0x14038CB80
void sub_000000014038C4A0(D2GameStrc*, ModeChange*, int); // 0x14038C4A0

// 0x1403D47E0
void sub_00000001403D47E0(D2GameStrc* game, D2UnitStrc* unit, int delay)
{
    if (!delay)
        delay = 1;
    if (!unit || unit->mode != 1) {
        ModeChange change;
        sub_000000014038CB80(unit, 1, &change);
        change.unit = unit;
        sub_000000014038C4A0(game, &change, 1);
    }
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2)
                sub_00000001402EB5B0(game, event);
        }
    }
    EVENT_SetEvent(game, unit, 2, game->frame + delay, 0, 0, 0);
}
