struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetEnabled(bool bEnabled);
    virtual void SetVisible(bool bVisible);
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline void Show_140CCAFE0(Widget* pPanel, const char* szName, bool bShow)
{
    Widget* pWidget = UI_FindDescendantByName(pPanel, szName);
    if (pWidget)
    {
        pWidget->SetVisible(bShow);
        pWidget->SetEnabled(bShow);
    }
}

struct Screen_140CCAFE0
{
    void ShowHeader(bool bShow);
};

// In the game, shows or hides the character creation panel's header parts: info, title, game type and legend.
// 0x0000000140CCAFE0
void Screen_140CCAFE0::ShowHeader(bool bShow)
{
    if (!g_0000000141DCF25F || !g_0000000141E076A8)
        return;
    Widget* pPanel = sub_0000000140620140(g_0000000141E076A8, "CharacterCreatePanel");
    if (!pPanel)
        return;
    Show_140CCAFE0(pPanel, "InfoContainer", bShow);
    Show_140CCAFE0(pPanel, "Title", bShow);
    Show_140CCAFE0(pPanel, "GameTypeBackground", bShow);
    Show_140CCAFE0(pPanel, "GameType", bShow);
    Show_140CCAFE0(pPanel, "CharacterCreateLegend", bShow);
}
