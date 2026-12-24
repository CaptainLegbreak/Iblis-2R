struct Widget
{
    char aPad[0x51];
    bool visible;                      // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

// True when the end-screen panel or its expansion variant is visible.
// 0x00000001400735D0
bool sub_00000001400735D0()
{
    Widget* pPanel = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "EndScreenPanel") : 0;
    Widget* pExpansion = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, "EndScreenPanelExpansion") : 0;
    if (pPanel && pPanel->visible)
        return true;
    if (pExpansion && pExpansion->visible)
        return true;
    return false;
}
