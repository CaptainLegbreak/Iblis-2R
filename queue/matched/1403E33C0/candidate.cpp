struct Game_140378920;
struct Unit;
void sub_0000000140378920(Game_140378920* pGame, Unit* pUnit, int nMode);   // 0x0000000140378920

// 0x00000001403E33C0
int sub_00000001403E33C0(void* pArg1, void* pArg2)
{
    sub_0000000140378920((Game_140378920*)pArg1, (Unit*)pArg2, 12);
    return 1;
}
