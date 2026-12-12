struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Unit;
struct Event {
    Game* game;
    Unit* unit;
};
void sub_0000000140378920(Game*, Unit*, int); // 0x140378920
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x1403E36B0
int sub_00000001403E36B0(Game* game, Event* event)
{
    Unit* unit = event->unit;
    sub_0000000140378920(game, unit, 11);
    sub_0000000140336310(game, unit, 2, game->frame + 15, nullptr, 0, 0, 0);
    return 1;
}
