struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void SetActive(bool bActive);    // 0x48
    virtual void SetVisible(bool bVisible);  // 0x50
    virtual WidgetType* GetType();           // 0x58
};
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
struct Panel_140CC4F00;
unsigned char sub_0000000140CC4F00(Panel_140CC4F00* pPanel);   // 0x0000000140CC4F00
extern bool g_0000000141CFC624;   // 0x0000000141CFC624
extern bool g_0000000141CFC625;   // 0x0000000141CFC625
extern char g_000000014189D816;   // 0x000000014189D816

struct Toggle_140CC4D90 : Widget
{
    char unk0x008[0xA88 - 0x8];
    bool bOn;                               // 0xA88
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Toggle_140CC4D90* AsToggle_140CC4D90(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014060BB50();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Toggle_140CC4D90*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsDropdown_140CC4D90(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001406559B0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Widget*)pWidget;
        }
    }
    return nullptr;
}

// Keeps what the panel's hardcore, ladder and expansion toggles show; without an expansion toggle the game version
// comes from the dropdown.
// 0x0000000140CC4D90
void sub_0000000140CC4D90(Widget* pPanel)
{
    Toggle_140CC4D90* pHardcore = AsToggle_140CC4D90(UI_FindDescendantByName(pPanel, "HardcoreCheckbox"));
    if (pHardcore)
        g_0000000141CFC624 = pHardcore->bOn;
    Toggle_140CC4D90* pLadder = AsToggle_140CC4D90(UI_FindDescendantByName(pPanel, "LadderToggle"));
    if (pLadder)
        g_0000000141CFC625 = pLadder->bOn;
    Toggle_140CC4D90* pExpansion = AsToggle_140CC4D90(UI_FindDescendantByName(pPanel, "ExpansionCheckbox"));
    if (pExpansion)
        g_000000014189D816 = pExpansion->bOn ? 2 : 1;
    else if (AsDropdown_140CC4D90(UI_FindDescendantByName(pPanel, "GameVersionDropdown")))
        g_000000014189D816 = sub_0000000140CC4F00((Panel_140CC4F00*)pPanel);
}
