struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct UnitEvent {
    unsigned char type;
    int frame;
    unsigned char reserved[48];
    UnitEvent* next;
};
struct Unit {
    unsigned char reserved[328];
    UnitEvent* events;
};
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int); // 0x1402EC310

void sub_00000001402EB5B0(Game*, UnitEvent*); // 0x1402EB5B0

// 0x1403D4950
void sub_00000001403D4950(Game* game, Unit* unit, int delay)
{
    if (unit) {
        UnitEvent* next;
        int earliest = 0;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2 && event->frame > 0 && (event->frame < earliest || !earliest))
                earliest = event->frame;
        }
        if (earliest && earliest != game->frame && earliest < game->frame + delay)
            return;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2)
                sub_00000001402EB5B0(game, event);
        }
    }
    EVENT_SetEvent(game, unit, 2, game->frame + delay, 0, 0, 0);
}
