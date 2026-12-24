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
struct Game_1402EB5B0;
struct Unit_1402EB5B0;
void sub_00000001402EB5B0(Game_1402EB5B0* pGame, Unit_1402EB5B0* pUnit);   // 0x00000001402EB5B0
MonsterStats* sub_0000000140067150(unsigned char, int); // 0x140067150
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x14042CE20
int sub_000000014042CE20(Game* game, Unit* unit)
{
    int delay = 11;
    if (unit) {
        if (unit->type == 1) {
            MonsterStats* stats = sub_0000000140067150(game->tableIndex, unit->classId);
            if (stats)
                delay = stats->delay;
        }
        for (Event* event = unit->events; event; ) {
            Event* next = event->next;
            if (event->type == 0)
                sub_00000001402EB5B0((Game_1402EB5B0*)game, (Unit_1402EB5B0*)event);
            event = next;
        }
    }
    sub_00000001402EC000(game, unit, 1, game->frame + delay, nullptr, 0, 0, 0);
    return 1;
}
