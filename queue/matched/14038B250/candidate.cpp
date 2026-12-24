struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Unit;
struct Event {
    Game* game;
    Unit* unit;
};
void sub_000000014032D230(Game*, Unit*, int); // 0x14032D230
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x14038B250
int sub_000000014038B250(Game* game, Event* event)
{
    Unit* unit = event->unit;
    sub_000000014032D230(game, unit, 11);
    sub_00000001402EC000(game, unit, 2, game->frame + 15, nullptr, 0, 0, 0);
    return 1;
}
