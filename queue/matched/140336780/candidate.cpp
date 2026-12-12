struct Game;
struct Unit;
void sub_0000000140336310(Game*, Unit*, int, unsigned int, void*, int, int, int); // 0x140336310

// 0x140336780
void sub_0000000140336780(Game* game, Unit* unit, int type, unsigned int frame, int param, int extra, int flags)
{
    sub_0000000140336310(game, unit, type, frame, nullptr, param, extra, flags);
}
