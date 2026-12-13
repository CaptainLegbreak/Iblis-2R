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
void sub_0000000140335020(Game*, UnitEvent*); // 0x140335020
void sub_0000000140336660(Game* game, Unit* unit, int a3, int a4, int a5, int a6, int a7); // 0x140336660

// Runs the unit's type-0 events, then hands the unit to 0x140336660.
// 0x1403798A0
void sub_00000001403798A0(Game* game, Unit* unit)
{
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 0)
                sub_0000000140335020(game, event);
        }
    }
    sub_0000000140336660(game, unit, 0, 0, 0, 0, 0);
}
