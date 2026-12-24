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
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001404D6FF0();   // 0x00000001404D6FF0
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001406B3350();   // 0x00000001406B3350
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001406643C0();   // 0x00000001406643C0
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_00000001406B3670();   // 0x00000001406B3670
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
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Style_1406732B0
{
    long long aValues[0x4B];                // 0x000
};
extern Style_1406732B0 g_0000000141A883D0;   // 0x0000000141A883D0
// The data every panel shares.
struct GlobalData : Widget
{
    Widget* m_spriteColoringHelper;         // 0x168
    Widget* m_languageFontRemapper;         // 0x170
    Widget* m_controllerCursorParameters;   // 0x178
    Widget* m_showItemsParameters;          // 0x180
    char unk0x188[0xD0];
    Style_1406732B0 m_style;                // 0x258

    void OnLoaded();
};

// Looks up the helpers among its children once they are loaded, and publishes the style.
// 0x000000014065BBC0
void GlobalData::OnLoaded()
{
    m_spriteColoringHelper = Cast(sub_0000000140667550(this, "SpriteColoringHelper"), sub_00000001404D6FF0);
    Widget* const pRemapper = Cast(sub_0000000140667550(this, "LanguageFontRemapper"), sub_00000001406B3350);
    // non-original: the member is set in both branches; that puts the flag's test before the store, as the original has it
    if (g_0000000141EBE4B7)
    {
        m_languageFontRemapper = pRemapper;
        m_controllerCursorParameters = Cast(sub_0000000140667550(this, "ControllerCursorParameters"), sub_00000001406643C0);
    }
    else
        m_languageFontRemapper = pRemapper;
    m_showItemsParameters = Cast(sub_0000000140667550(this, "ShowItemsParameters"), sub_00000001406B3670);
    g_0000000141A883D0 = m_style;
}
