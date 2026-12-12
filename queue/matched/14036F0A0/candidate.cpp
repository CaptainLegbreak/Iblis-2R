struct Unit {
    int type, classId, id, mode;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct ObjectData {
    unsigned char reserved[254];
    bool blocked;
    unsigned char padding;
    bool enabled;
};
struct Event {
    Game* game;
    Unit* unit;
    unsigned char padding[16];
    ObjectData* data;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14036F0A0
void sub_000000014036F0A0(Event* event)
{
    if (event->data->enabled && (!event->unit || event->unit->mode == 0) && !event->data->blocked)
        sub_000000014027F320(event->unit, 2);
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 0, game->frame + 25, nullptr, 0, 0, 0);
}
