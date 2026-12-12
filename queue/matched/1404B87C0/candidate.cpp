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

// 0x1404B87C0
void sub_00000001404B87C0(Game* game, Unit* unit)
{
    int earliest;
    UnitEvent* next;
    if (unit) {
        earliest = 0;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2 && event->frame > 0 && (event->frame < earliest || !earliest))
                earliest = event->frame;
        }
    } else {
        earliest = 0;
    }
    if (earliest <= 0 || earliest > static_cast<int>(game->frame + 50))
        sub_0000000140336780(game, unit, 2, game->frame + 50, 0, 0, 0);
}
