struct Range_140613270
{
    void* pBegin;
    void* pEnd;

    Range_140613270(const Range_140613270& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};

void* sub_0000000140479150(Range_140613270 tRange);   // 0x0000000140479150
void sub_0000000140605FC0();   // 0x0000000140605FC0

struct Game_140683CB0
{
    char pad000[0x558];
    Range_140613270 tRange;                 // 0x558
    char pad568[0x18];
    void* pResult;                          // 0x580
    char pad588[0x1FC];
    bool b784;                              // 0x784
};

extern Game_140683CB0* g_0000000141E07B00;   // 0x0000000141E07B00

// 0x00000001406181D0
void sub_00000001406181D0()
{
    sub_0000000140605FC0();
    Game_140683CB0* pGame = g_0000000141E07B00;
    if (pGame)
        pGame->pResult = sub_0000000140479150(pGame->tRange);
}
