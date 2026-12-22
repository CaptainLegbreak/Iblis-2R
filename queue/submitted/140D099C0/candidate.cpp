struct WidgetClass140D0AD30
{
    char pUnused00[0x10];
    WidgetClass140D0AD30* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140D0AD30* GetClass();
};
struct D2Object140D33A80Strc;
// Two functions carry this name in the tree; the one that looks among a panel's own children stands in a namespace here.
namespace Panel {
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*); // 0x140667550
}
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetClass140D0AD30* sub_0000000140658580();   // 0x0000000140658580
// iblis: differs returns the class descriptor this cast checks against

void sub_0000000140D09C60(Widget* pPanel);   // 0x0000000140D09C60

struct UI
{
    unsigned char aUnknown000[0xB9];
    bool bEnabled;                         // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct ChatPanel_140D099C0
{
    char pad000[0x168];
    Widget* pGlobalList;                    // 0x168
    Widget* pQuickList;                     // 0x170
    Widget* pBackground;                    // 0x178
};

// Returns the widget only when its class is (or derives from) the list container class.
static __forceinline Widget* AsListContainer_140D099C0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140D0AD30* pWanted = sub_0000000140658580();
        for (WidgetClass140D0AD30* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return pWidget;
        }
    }
    return 0;
}

// Chat panel load: finds its two list containers and its message background by name, then runs the
// disabled-mode setup (0x140D09C60) when the UI is not enabled.
// 0x0000000140D099C0
void sub_0000000140D099C0(ChatPanel_140D099C0* pPanel)
{
    pPanel->pGlobalList = AsListContainer_140D099C0((Widget*)Panel::UI_FindDescendantByName((D2Object140D33A80Strc*)pPanel, "GlobalChatListContainer"));
    pPanel->pQuickList = AsListContainer_140D099C0((Widget*)Panel::UI_FindDescendantByName((D2Object140D33A80Strc*)pPanel, "QuickChatListContainer"));
    pPanel->pBackground = UI_FindDescendantByName((Widget*)pPanel, "MessageBackground");
    bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (!enabled)
        sub_0000000140D09C60((Widget*)pPanel);
}
