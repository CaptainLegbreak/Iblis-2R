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
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
struct Panel_140D48C80;
unsigned char sub_0000000140D48C80(Panel_140D48C80* pPanel);   // 0x0000000140D48C80
extern bool g_0000000141DEB859;   // 0x0000000141DEB859
extern bool g_0000000141DEB858;   // 0x0000000141DEB858
extern char g_000000014198C8A6;   // 0x000000014198C8A6

struct Toggle_140D48B10 : Widget
{
    char unk0x008[0xA88 - 0x8];
    bool bOn;                               // 0xA88
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Toggle_140D48B10* AsToggle_140D48B10(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014067B4F0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Toggle_140D48B10*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Widget* AsDropdown_140D48B10(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001406C5290();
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
// 0x0000000140D48B10
void sub_0000000140D48B10(Widget* pPanel)
{
    Toggle_140D48B10* pHardcore = AsToggle_140D48B10(UI_FindDescendantByName(pPanel, "HardcoreCheckbox"));
    if (pHardcore)
        g_0000000141DEB859 = pHardcore->bOn;
    Toggle_140D48B10* pLadder = AsToggle_140D48B10(UI_FindDescendantByName(pPanel, "LadderToggle"));
    if (pLadder)
        g_0000000141DEB858 = pLadder->bOn;
    Toggle_140D48B10* pExpansion = AsToggle_140D48B10(UI_FindDescendantByName(pPanel, "ExpansionCheckbox"));
    if (pExpansion)
        g_000000014198C8A6 = pExpansion->bOn ? 2 : 1;
    else if (AsDropdown_140D48B10(UI_FindDescendantByName(pPanel, "GameVersionDropdown")))
        g_000000014198C8A6 = sub_0000000140D48C80((Panel_140D48C80*)pPanel);
}
