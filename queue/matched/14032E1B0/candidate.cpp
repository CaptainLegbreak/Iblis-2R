// argument 4 of sub_00000001402EC260 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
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
void sub_00000001402EC260(Game*, Unit*, int, unsigned int, int, int, int); // 0x1402EC260

void sub_00000001402EB5B0(Game*, UnitEvent*); // 0x1402EB5B0

// 0x14032E1B0
void sub_000000014032E1B0(Game* game, Unit* unit)
{
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 0)
                sub_00000001402EB5B0(game, event);
        }
    }
    sub_00000001402EC260(game, unit, 0, 0, 0, 0, 0);
}
