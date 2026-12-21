void sub_0000000140151020(int nUnused, int nLeft, int nUnused2, int nRight);   // 0x0000000140151020

extern int g_000000014198C30C;   // 0x000000014198C30C
extern int g_0000000141EC1690;   // 0x0000000141EC1690
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7

// Sets the layout mode: 0 full width, 1 shifted left by a quarter, 2 shifted right by a quarter, 3 full width and
// the four mode globals cleared.
// 0x000000014008F9E0
void sub_000000014008F9E0(int nMode)
{
    int nWidth = g_000000014198C30C;
    int nQuarter = nWidth / 4;
    g_0000000141EC1690 = nMode;
    switch (nMode)
    {
    case 0:
        sub_0000000140151020(0, 0, 0, nWidth);
        break;
    case 1:
        sub_0000000140151020(0, -nQuarter, 0, nWidth - nQuarter);
        break;
    case 2:
        sub_0000000140151020(0, nQuarter, 0, nWidth + nQuarter);
        break;
    case 3:
        sub_0000000140151020(0, 0, 0, nWidth);
        g_0000000141EC1650 = 0;
        g_0000000141EC1648 = 0;
        g_0000000141EBE5C6 = 0;
        g_0000000141EBE5C7 = 0;
        break;
    }
}
