struct Game_14032D230;
struct Unit;
void sub_000000014032D230(Game_14032D230* pGame, Unit* pUnit, int nMode);   // 0x000000014032D230
struct Arg { void* a; void* b; };

// 0x000000014038B9E0
int sub_000000014038B9E0(void* p, Arg* arg)
{
    sub_000000014032D230((Game_14032D230*)p, (Unit*)arg->b, 6);
    return 1;
}
