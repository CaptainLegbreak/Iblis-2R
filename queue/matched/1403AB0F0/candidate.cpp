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

// 0x1403AB0F0
void sub_00000001403AB0F0(Game* game, Unit* unit)
{
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 2)
                sub_0000000140335020(game, event);
        }
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 3)
                sub_0000000140335020(game, event);
        }
    }
}
