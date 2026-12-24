struct Game_14032D230;
struct Unit;
void sub_000000014032D230(Game_14032D230* pGame, Unit* pUnit, int nMode);   // 0x000000014032D230

// 0x000000014038AE80
int sub_000000014038AE80(void* pArg1, void* pArg2)
{
    sub_000000014032D230((Game_14032D230*)pArg1, (Unit*)pArg2, 12);
    return 1;
}
