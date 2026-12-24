struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Unit;
int sub_000000014020E750(Unit* unit, int stat, unsigned short layer);   // 0x000000014020E750
bool sub_00000001402D3C00(Game*, Unit*, int, int); // 0x1402D3C00
void Event(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x1402EC000

// 0x1402D3B50
int sub_00000001402D3B50(Game* game, Unit* unit, int stat, int param, int value)
{
    int rate = sub_000000014020E750(unit, stat, 0);
    if (!rate)
        return 0;
    if (sub_00000001402D3C00(game, unit, param, value)) {
        int delay = 2500 / rate + 1;
        if (delay < 125)
            delay = 125;
        Event(game, unit, 3, game->frame + delay, nullptr, 0, 0, 0);
    }
    return 1;
}
