struct Range_140682C20
{
    void* pBegin;
    void* pEnd;

    Range_140682C20(const Range_140682C20& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_00000001404C50D0(Range_140682C20 tRange);   // 0x00000001404C50D0
void sub_0000000140675870();   // 0x0000000140675870

struct Game_140683CB0
{
    char pad000[0x558];
    Range_140682C20 tRange;                 // 0x558
    char pad568[0x18];
    void* pResult;                          // 0x580
    char pad588[0x1FC];
    bool b784;                              // 0x784
};

extern Game_140683CB0* g_0000000141EF6968;   // 0x0000000141EF6968

// 0x0000000140687BC0
void sub_0000000140687BC0()
{
    sub_0000000140675870();
    Game_140683CB0* pGame = g_0000000141EF6968;
    if (pGame)
        pGame->pResult = sub_00000001404C50D0(pGame->tRange);
}
