struct Widget
{
    char pad00[0x51];
    bool visible;                          // 0x51
};
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60
void sub_000000014007F750(int nEvent);   // 0x000000014007F750
extern int g_0000000141D68240;   // 0x0000000141D68240
extern int g_0000000141EC1664;   // 0x0000000141EC1664
extern int g_0000000141D68288;   // 0x0000000141D68288
extern unsigned char g_0000000141D6826D; // 0x141D6826D

// Raises the end-of-game events for the current mode, then records whether the end screen panel is hidden.
// 0x00000001400FA1D0
void sub_00000001400FA1D0()
{
    if ((g_0000000141D68240 == 6 || g_0000000141D68240 == 8) && !g_0000000141EC1664)
        sub_000000014007F750(9);
    if ((g_0000000141D68240 == 1 || g_0000000141D68240 == 2) && g_0000000141D68288)
        sub_000000014007F750(8);
    Widget* pPanel;
    if (g_0000000141EF6910 && (pPanel = sub_000000014068FC60(g_0000000141EF6910, "EndScreenPanel")) != nullptr && pPanel->visible)
        g_0000000141D6826D = 0;
    else
        g_0000000141D6826D = 1;
}
