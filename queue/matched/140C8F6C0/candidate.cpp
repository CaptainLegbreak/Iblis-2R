// A widget's runtime type: types chain to their base at 0x10.
struct WidgetType_140C8F6C0
{
    char unk0x00[0x10];
    WidgetType_140C8F6C0* pBase;     // 0x10
};

struct Widget
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void SetVisible(bool bVisible);     // 0x48
    virtual void SetActive(bool bActive);       // 0x50
    virtual WidgetType_140C8F6C0* GetType();    // 0x58
    char unk0x08[0x51 - 0x08];
    bool visible;                               // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_0000000140C72670();   // 0x0000000140C72670

// The widget when its type is the settings panel's type or derives from it.
inline Widget* AsSettingsPanel_140C8F6C0(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType_140C8F6C0* pWanted = (WidgetType_140C8F6C0*)sub_0000000140C72670();
    for (WidgetType_140C8F6C0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline Widget* FindSettingsPanel_140C8F6C0(const char* szName)
{
    if (!g_0000000141E076A8)
        return nullptr;
    return AsSettingsPanel_140C8F6C0(sub_0000000140620140(g_0000000141E076A8, szName));
}

// The settings panel to use: the main one when it is visible, otherwise the online game's one.
// 0x0000000140C8F6C0
Widget* sub_0000000140C8F6C0()
{
    Widget* pPanel = FindSettingsPanel_140C8F6C0("SettingsPanel");
    if (pPanel && pPanel->visible)
        return pPanel;
    return FindSettingsPanel_140C8F6C0("OnlineGameSettingsPanel");
}
