struct Game_140378920;
struct Unit;
void sub_0000000140378920(Game_140378920* pGame, Unit* pUnit, int nMode);   // 0x0000000140378920
struct Arg { void* a; void* b; };

// 0x00000001403E3F80
int sub_00000001403E3F80(void* p, Arg* arg)
{
    sub_0000000140378920((Game_140378920*)p, (Unit*)arg->b, 6);
    return 1;
}
