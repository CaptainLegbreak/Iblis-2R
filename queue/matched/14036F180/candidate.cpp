struct Unit {
    int type, classId, id, mode;
};
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14036F180
void sub_000000014036F180(Event* event)
{
    Game* game = event->game;
    sub_0000000140336310(game, event->unit, 3, game->frame + 25, nullptr, 0, 0, 0);
}
