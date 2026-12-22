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
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

inline void Show_140D4ED70(Widget* pPanel, const char* szName, bool bShow)
{
    Widget* pWidget = UI_FindDescendantByName(pPanel, szName);
    if (pWidget)
    {
        pWidget->SetVisible(bShow);
        pWidget->SetEnabled(bShow);
    }
}

struct Screen_140D4ED70
{
    void ShowHeader(bool bShow);
};

// In the game, shows or hides the character creation panel's header parts: info, title, game type and legend.
// 0x0000000140D4ED70
void Screen_140D4ED70::ShowHeader(bool bShow)
{
    if (!g_0000000141EBE4B7 || !g_0000000141EF6910)
        return;
    Widget* pPanel = sub_000000014068FC60(g_0000000141EF6910, "CharacterCreatePanel");
    if (!pPanel)
        return;
    Show_140D4ED70(pPanel, "InfoContainer", bShow);
    Show_140D4ED70(pPanel, "Title", bShow);
    Show_140D4ED70(pPanel, "GameTypeBackground", bShow);
    Show_140D4ED70(pPanel, "GameType", bShow);
    Show_140D4ED70(pPanel, "CharacterCreateLegend", bShow);
}
