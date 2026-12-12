struct Unit;
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_000000014027F320(Unit*, int); // 0x14027F320
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x1404282C0
void sub_00000001404282C0(Event* event)
{
    sub_000000014027F320(event->unit, 1);
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 7, game->frame + 25, nullptr, 0, 0, 0);
}
