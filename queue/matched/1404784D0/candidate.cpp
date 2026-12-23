struct Game {
    unsigned char reserved[262];
    unsigned char tableIndex;
    unsigned char padding[105];
    unsigned int frame;
};
struct MonsterStats {
    unsigned char reserved[264];
    unsigned char delay;
};
struct Event {
    unsigned char type;
    unsigned char reserved[55];
    Event* next;
};
struct Unit {
    int type;
    int classId;
    unsigned char reserved[320];
    Event* events;
};
struct Game_140335020;
struct Unit_140335020;
void sub_0000000140335020(Game_140335020* pGame, Unit_140335020* pUnit);   // 0x0000000140335020
MonsterStats* sub_000000014006CB50(unsigned char, int); // 0x14006CB50
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x1404784D0
int sub_00000001404784D0(Game* game, Unit* unit)
{
    int delay = 11;
    if (unit) {
        if (unit->type == 1) {
            MonsterStats* stats = sub_000000014006CB50(game->tableIndex, unit->classId);
            if (stats)
                delay = stats->delay;
        }
        for (Event* event = unit->events; event; ) {
            Event* next = event->next;
            if (event->type == 0)
                sub_0000000140335020((Game_140335020*)game, (Unit_140335020*)event);
            event = next;
        }
    }
    sub_0000000140336310(game, unit, 1, game->frame + delay, nullptr, 0, 0, 0);
    return 1;
}
