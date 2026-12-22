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
void sub_0000000140336780(Game*, Unit*, int, unsigned int, int, int, int); // 0x140336780

void sub_0000000140335020(Game*, UnitEvent*); // 0x140335020

// 0x14042C720
void sub_000000014042C720(Game* game, Unit* unit, int delay)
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
                sub_0000000140335020(game, event);
        }
    }
    sub_0000000140336780(game, unit, 2, game->frame + delay, 0, 0, 0);
}
