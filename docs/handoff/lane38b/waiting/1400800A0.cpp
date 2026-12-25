// The callee reads neither the first, the third nor the last argument; their values are not known.
void sub_0000000140125EE0(int nUnused, int nLeft, int nUnused2, int nRight, int nUnused4);   // 0x0000000140125EE0

extern int g_000000014189D27C;   // 0x000000014189D27C
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF

// Sets the layout mode: 0 full width, 1 shifted left by a quarter, 2 shifted right by a quarter, 3 full width and
// the four mode globals cleared.
// 0x00000001400800A0
void sub_00000001400800A0(int nMode)
{
    int nWidth = g_000000014189D27C;
    int nQuarter = nWidth / 4;
    g_0000000141DD23B8 = nMode;
    switch (nMode)
    {
    case 0:
        sub_0000000140125EE0(0, 0, 0, nWidth, 0);
        break;
    case 1:
        sub_0000000140125EE0(0, -nQuarter, 0, nWidth - nQuarter, 0);
        break;
    case 2:
        sub_0000000140125EE0(0, nQuarter, 0, nWidth + nQuarter, 0);
        break;
    case 3:
        sub_0000000140125EE0(0, 0, 0, nWidth, 0);
        g_0000000141DD2378 = 0;
        g_0000000141DD2370 = 0;
        g_0000000141DCF2EE = 0;
        g_0000000141DCF2EF = 0;
        break;
    }
}
