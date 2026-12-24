extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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

// 0x140324E30
void sub_0000000140324E30(Event* event)
{
    Unit* unit = event->unit;
    if (!unit)
        return;
    if (unit->mode != 2) {
        _ReadWriteBarrier();
        if (unit->mode != 1)
            return;
    }
    Game* game = event->game;
    sub_00000001402EC000(game, unit, 9, game->frame + 35, nullptr, 0, 0, 0);
}
