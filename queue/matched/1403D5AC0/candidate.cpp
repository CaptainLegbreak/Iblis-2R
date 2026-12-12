struct Game;
struct Unit {
    int type;
    unsigned char reserved[212];
    Game* game;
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

// 0x1403D5AC0
void sub_00000001403D5AC0(Unit* unit, unsigned char eventParam)
{
    if (!unit || unit->type != 1)
        return;
    Game* game = unit->game;
    if (game)
        sub_0000000140336310(game, unit, 7, game->frame + 75, nullptr, eventParam, 0, 0);
}
