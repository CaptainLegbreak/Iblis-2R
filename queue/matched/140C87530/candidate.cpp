struct WidgetClass140C887D0
{
    char pUnused00[0x10];
    WidgetClass140C887D0* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140C887D0* GetClass();
};
struct D2Object140CB0CD0Strc;
// Two functions carry this name in the tree; the one that looks among a panel's own children stands in a namespace here.
namespace Panel {
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*); // 0x1405F7C10
}
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetClass140C887D0* sub_00000001405E8C40();   // 0x00000001405E8C40
// iblis: differs returns the class descriptor this cast checks against

void sub_0000000140C877D0(Widget* pPanel);   // 0x0000000140C877D0

struct UI
{
    unsigned char aUnknown000[0xB9];
    bool bEnabled;                         // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

struct ChatPanel_140C87530
{
    char pad000[0x168];
    Widget* pGlobalList;                    // 0x168
    Widget* pQuickList;                     // 0x170
    Widget* pBackground;                    // 0x178
};

// Returns the widget only when its class is (or derives from) the list container class.
static __forceinline Widget* AsListContainer_140C87530(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140C887D0* pWanted = sub_00000001405E8C40();
        for (WidgetClass140C887D0* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return pWidget;
        }
    }
    return 0;
}

// Chat panel load: finds its two list containers and its message background by name, then runs the
// disabled-mode setup (0x140C877D0) when the UI is not enabled.
// 0x0000000140C87530
void sub_0000000140C87530(ChatPanel_140C87530* pPanel)
{
    pPanel->pGlobalList = AsListContainer_140C87530((Widget*)Panel::UI_FindDescendantByName((D2Object140CB0CD0Strc*)pPanel, "GlobalChatListContainer"));
    pPanel->pQuickList = AsListContainer_140C87530((Widget*)Panel::UI_FindDescendantByName((D2Object140CB0CD0Strc*)pPanel, "QuickChatListContainer"));
    pPanel->pBackground = UI_FindDescendantByName((Widget*)pPanel, "MessageBackground");
    bool enabled = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
    if (!enabled)
        sub_0000000140C877D0((Widget*)pPanel);
}
