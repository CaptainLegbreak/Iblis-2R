struct Widget
{
    char aPad[0x51];
    bool visible;                      // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

// True when the end-screen panel or its expansion variant is visible.
// 0x000000014007F6D0
bool sub_000000014007F6D0()
{
    Widget* pPanel = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "EndScreenPanel") : 0;
    Widget* pExpansion = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, "EndScreenPanelExpansion") : 0;
    if (pPanel && pPanel->visible)
        return true;
    if (pExpansion && pExpansion->visible)
        return true;
    return false;
}
