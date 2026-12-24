// iblis: std:c++17
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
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
    virtual void Slot9(int nUnused);        // +0x48
    virtual void Slot10(int nUnused);       // +0x50
    virtual WidgetType* GetType();          // +0x58
    const char* szName;                     // 0x08
    char unk0x10[0x158];
};
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_000000014048A8A0();   // 0x000000014048A8A0
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_0000000140643B60();   // 0x0000000140643B60
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001405F4A80();   // 0x00000001405F4A80
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_0000000140643E80();   // 0x0000000140643E80
// iblis: differs the same function, seen through the types this unit names
// A widget as the class asked for, or null when it isn't one.
__forceinline Widget* Cast(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Style_140603A00
{
    long long aValues[0x4B];                // 0x000
};
extern Style_140603A00 g_00000001419991D0;   // 0x00000001419991D0
// The data every panel shares.
struct GlobalData : Widget
{
    Widget* m_spriteColoringHelper;         // 0x168
    Widget* m_languageFontRemapper;         // 0x170
    Widget* m_controllerCursorParameters;   // 0x178
    Widget* m_showItemsParameters;          // 0x180
    char unk0x188[0xD0];
    Style_140603A00 m_style;                // 0x258

    void OnLoaded();
};

// Looks up the helpers among its children once they are loaded, and publishes the style.
// 0x00000001405EC270
void GlobalData::OnLoaded()
{
    m_spriteColoringHelper = Cast(sub_00000001405F7C10(this, "SpriteColoringHelper"), sub_000000014048A8A0);
    Widget* const pRemapper = Cast(sub_00000001405F7C10(this, "LanguageFontRemapper"), sub_0000000140643B60);
    // non-original: the member is set in both branches; that puts the flag's test before the store, as the original has it
    if (g_0000000141DCF25F)
    {
        m_languageFontRemapper = pRemapper;
        m_controllerCursorParameters = Cast(sub_00000001405F7C10(this, "ControllerCursorParameters"), sub_00000001405F4A80);
    }
    else
        m_languageFontRemapper = pRemapper;
    m_showItemsParameters = Cast(sub_00000001405F7C10(this, "ShowItemsParameters"), sub_0000000140643E80);
    g_00000001419991D0 = m_style;
}
