struct Unit {
    int type, classId, id, mode;
};
struct ObjectRecord {
    unsigned char reserved[156];
    unsigned int duration;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Event {
    Game* game;
    Unit* unit;
    unsigned char reserved[16];
    ObjectRecord* record;
};
void sub_0000000140238380(Unit*, int); // 0x140238380
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x140324290
void sub_0000000140324290(Event* event)
{
    if (event->unit && event->unit->mode != 0)
        return;
    sub_0000000140238380(event->unit, 1);
    Game* game = event->game;
    sub_00000001402EC000(game, event->unit, 7, game->frame + 27, nullptr, 0, 0, 0);
    game = event->game;
    sub_00000001402EC000(game, event->unit, 1, game->frame + 1 + (event->record->duration >> 8), nullptr, 0, 0, 0);
}
