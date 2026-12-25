struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                    // 0x10
};
struct TabMessage_140C2D480
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    const char* pData;                      // 0x10
    bool bText;                             // 0x18

    const char* GetText() const { return pData && bText ? pData : nullptr; }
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
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
    char pad008[0x558 - 0x08];
    int nTabs;                              // 0x558
    char pad55C[0xB50 - 0x55C];
    TabMessage_140C2D480 aTabs[1];           // 0xB50
};
struct Panel_140C2D480
{
    char pad000[0x1A0];
    int nPage;                              // 0x1A0
};
Widget* sub_00000001405F7C10(Widget* pObject, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
WidgetType* sub_00000001405F8B00();   // 0x00000001405F8B00
extern const char g_00000001416552B1[];   // 0x00000001416552B1
extern const char g_0000000141655731[];   // 0x0000000141655731
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct String_1406204B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x32];                     // 0x18

    String_1406204B0(const char* pText);   // 0x00000001406204B0
    String_1406204B0(const String_1406204B0& tOther);
};
int sub_0000000140C2E2D0(Panel_140C2D480* pPanel, String_1406204B0 tKey);   // 0x0000000140C2E2D0
// iblis: differs the string is made in place as the by-value argument; its first two members are the key
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0

inline Widget* UI_CastWidget(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

// Selects the tab whose message opens the page that is shown.
// 0x0000000140C2D480
void sub_0000000140C2D480(Panel_140C2D480* pPanel)
{
    Widget* pTabs = UI_CastWidget(sub_00000001405F7C10(reinterpret_cast<Widget*>(pPanel), "ChronicleTabs"), sub_00000001405F8B00);
    if (!pTabs)
        return;
    for (int i = 0; i < pTabs->nTabs; ++i)
    {
        const TabMessage_140C2D480& tTab = pTabs->aTabs[i];
        if (tTab.nTarget == sub_000000014005FAB0(g_00000001416552B1, 0xaf63fe4c86022652ull) && tTab.nAction == sub_000000014005FAB0(g_0000000141655731, 0xaf64094c86023903ull))
        {
            if (pPanel->nPage == sub_0000000140C2E2D0(pPanel, String_1406204B0(tTab.GetText())))
            {
                sub_00000001405FADC0(pTabs, i, 0);
                break;
            }
        }
    }
}
