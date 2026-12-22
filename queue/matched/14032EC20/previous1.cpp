struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct StatList;
struct StatRecord;
struct Event {
    unsigned char type;
    unsigned char reserved[3];
    int frame;
    unsigned char padding[48];
    Event* next;
};
struct Unit {
    unsigned char reserved[136];
    StatList* stats;
    unsigned char padding[184];
    Event* events;
    unsigned char unused[109];
    unsigned char tableIndex;
};
StatRecord* sub_00000001400F94C0(unsigned char, int); // 0x1400F94C0
int sub_0000000140250F10(StatList*, int, StatRecord*); // 0x140250F10
void sub_0000000140336780(Game*, Unit*, int, unsigned int, int, int, int); // 0x140336780

// 0x14032EC20
void sub_000000014032EC20(Game* game, Unit* unit)
{
    if (!unit)
        return;
    StatList* stats = unit->stats;
    if (!stats)
        return;
    StatRecord* record = sub_00000001400F94C0(unit->tableIndex, 253);
    if (!record)
        return;
    int rate = sub_0000000140250F10(stats, 253 << 16, record);
    if (!rate)
        return;
    int earliest = 0;
    for (Event* event = unit->events; event; ) {
        Event* next = event->next;
        if (event->type == 3 && event->frame > 0 && (event->frame < earliest || !earliest))
            earliest = event->frame;
        event = next;
    }
    if (!earliest)
        sub_0000000140336780(game, unit, 3, game->frame + 2500 / rate + 1, 0, 0, 0);
}
