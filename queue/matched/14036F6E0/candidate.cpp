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
void sub_000000014027F320(Unit*, int); // 0x14027F320
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14036F6E0
void sub_000000014036F6E0(Event* event)
{
    if (event->unit && event->unit->mode != 0)
        return;
    sub_000000014027F320(event->unit, 1);
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 7, game->frame + 27, nullptr, 0, 0, 0);
    game = event->game;
    sub_0000000140336310(game, event->unit, 1, game->frame + 1 + (event->record->duration >> 8), nullptr, 0, 0, 0);
}
