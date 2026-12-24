struct Unit;
struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Event {
    Game* game;
    Unit* unit;
};
void sub_0000000140238380(Unit*, int); // 0x140238380
void sub_00000001402EC000(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x1403D0240
void sub_00000001403D0240(Event* event)
{
    sub_0000000140238380(event->unit, 1);
    Game* game = event->game;
    sub_00000001402EC000(game, event->unit, 7, game->frame + 25, nullptr, 0, 0, 0);
}
