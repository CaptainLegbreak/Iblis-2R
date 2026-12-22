// A widget's runtime type: types chain to their base at 0x10.
struct WidgetType_140D12120
{
    char unk0x00[0x10];
    WidgetType_140D12120* pBase;     // 0x10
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
    virtual WidgetType_140D12120* GetType();    // 0x58
    char unk0x08[0x51 - 0x08];
    bool visible;                               // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140CF3040();   // 0x0000000140CF3040

// The widget when its type is the settings panel's type or derives from it.
inline Widget* AsSettingsPanel_140D12120(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType_140D12120* pWanted = (WidgetType_140D12120*)sub_0000000140CF3040();
    for (WidgetType_140D12120* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline Widget* FindSettingsPanel_140D12120(const char* szName)
{
    if (!g_0000000141EF6910)
        return nullptr;
    return AsSettingsPanel_140D12120(sub_000000014068FC60(g_0000000141EF6910, szName));
}

// The settings panel to use: the main one when it is visible, otherwise the online game's one.
// 0x0000000140D12120
Widget* sub_0000000140D12120()
{
    Widget* pPanel = FindSettingsPanel_140D12120("SettingsPanel");
    if (pPanel && pPanel->visible)
        return pPanel;
    return FindSettingsPanel_140D12120("OnlineGameSettingsPanel");
}
