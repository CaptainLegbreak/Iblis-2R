// 0x00000001404179C0  D2Game debug flag
// D2R-only (debug): sets a game-side debug flag (read by 0x1404179B0), toggled from the client's debug panel.

extern int g_0000000142AA604C;   // 0x0000000142AA604C

// 0x00000001404179C0
void sub_00000001404179C0(int nValue)
{
    g_0000000142AA604C = nValue;
}
