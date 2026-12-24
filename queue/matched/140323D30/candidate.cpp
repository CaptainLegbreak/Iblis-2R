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
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x140323D30
void sub_0000000140323D30(Event* event)
{
    Game* game = event->game;
    sub_00000001402EC000(game, event->unit, 3, game->frame + 25, nullptr, 0, 0, 0);
}
