struct Game {
    unsigned char reserved[368];
    unsigned int frame;
};
struct Unit;
int sub_0000000140254590(Unit* unit, int stat, unsigned short layer);   // 0x0000000140254590
bool sub_000000014031D6B0(Game*, Unit*, int, int); // 0x14031D6B0
void Event(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x14031D600
int sub_000000014031D600(Game* game, Unit* unit, int stat, int param, int value)
{
    int rate = sub_0000000140254590(unit, stat, 0);
    if (!rate)
        return 0;
    if (sub_000000014031D6B0(game, unit, param, value)) {
        int delay = 2500 / rate + 1;
        if (delay < 125)
            delay = 125;
        Event(game, unit, 3, game->frame + delay, nullptr, 0, 0, 0);
    }
    return 1;
}
