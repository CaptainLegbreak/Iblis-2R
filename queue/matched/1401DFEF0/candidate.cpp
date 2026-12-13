bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0

extern char g_0000000141EBE4B7;      // 0x0000000141EBE4B7

// Classifies the current state from four checks: 0 when 13 or 22 holds, 1 for 11, 2 for 30 (only with the flag set), else 3.
// 0x00000001401DFEF0
int sub_00000001401DFEF0()
{
    if (sub_00000001400A03E0(13) || sub_00000001400A03E0(22))
        return 0;
    if (sub_00000001400A03E0(11))
        return 1;
    if (g_0000000141EBE4B7 && sub_00000001400A03E0(30))
        return 2;
    return 3;
}
