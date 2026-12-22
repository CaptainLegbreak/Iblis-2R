struct Game;
struct Unit;
void sub_00000001402CDA70(Game*, Unit*, int, unsigned int, void*, int, int, int, int, int, int); // 0x00000001402CDA70

// 0x00000001402CEDB0
int sub_00000001402CEDB0(Game* game, Unit* unit, int type, unsigned int frame, void* pParam, int param, int extra, int flags, int last)
{
    sub_00000001402CDA70(game, unit, type, frame, pParam, 0x7F, extra, 0, flags, last, 1);
    return param;
}
