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
void sub_00000001402EB5B0(Game*, UnitEvent*); // 0x1402EB5B0

// 0x140389D00
int sub_0000000140389D00(Game* game, Unit* unit)
{
    if (unit) {
        UnitEvent* next;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 0)
                sub_00000001402EB5B0(game, event);
        }
    }
    return 1;
}
