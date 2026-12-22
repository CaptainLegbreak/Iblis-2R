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

// 0x1403367C0
bool sub_00000001403367C0(Game* game, Unit* unit, int, unsigned int frame)
{
    int earliest;
    UnitEvent* next;
    if (unit) {
        earliest = 0;
        for (UnitEvent* event = unit->events; event; event = next) {
            next = event->next;
            if (event->type == 3 && event->frame > 0 && (event->frame < earliest || !earliest))
                earliest = event->frame;
        }
    } else {
        earliest = 0;
    }
    if (earliest)
        return false;
    sub_0000000140336780(game, unit, 3, frame, 0, 0, 0);
    return true;
}
