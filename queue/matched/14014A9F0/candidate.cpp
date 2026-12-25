extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern bool g_0000000141DEBC30;   // 0x0000000141DEBC30
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
void sub_0000000140159430();   // 0x0000000140159430
void sub_00000001401465F0();   // 0x00000001401465F0
void sub_00000001401655A0();   // 0x00000001401655A0
inline void CloseTalk_14014A9F0()
{
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
}

// Ends the talk with the NPC, whatever step it is at.
// 0x000000014014A9F0
void sub_000000014014A9F0()
{
    const int nStep = g_0000000141DEBC34;
    if (nStep == 1)
    {
        g_0000000141DEBC30 = false;
        CloseTalk_14014A9F0();
    }
    else if (nStep >= 2 && nStep <= 5)
    {
        sub_00000001400909B0(11, 0);
        CloseTalk_14014A9F0();
        sub_0000000140159430();
    }
    else if (nStep == 6)
        sub_00000001401655A0();
    else if (g_0000000141DEBC30)
    {
        g_0000000141DEBC30 = false;
        CloseTalk_14014A9F0();
    }
    sub_00000001401465F0();
    g_0000000141DEBC34 = 0;
}
