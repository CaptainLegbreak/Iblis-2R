// The loot filter's rule details: their own messages, and undoing with Ctrl+Z or the controller, whose buttons also move
// between the parts of the panel.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    struct Group_140C70AC0* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget;
struct Input_140C70AC0
{
    char pad00[0x10];
    int nButton;                            // 0x10
};
struct Event_140C70AC0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    Input_140C70AC0* pInput;                        // 0x10
};
struct Widget
{
    char pad00[0x160];
    void* handle;                           // 0x160
    void* selected;                         // 0x168
};
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
struct Group_140C70AC0
{
    char pad000[0x180];
    char tSelection[8];                     // 0x180
    Widget* pActive;                        // 0x188
    char pad190[0x198 - 0x190];
    Widget* pShown;                         // 0x198

    void Show(Widget* pWidget)
    {
        void* pHandle = pWidget->handle;
        if (!pHandle)
            pHandle = sub_00000001405FEBE0(reinterpret_cast<Screen_1405FEBE0*>(pWidget));
        pWidget->handle = pHandle;
        sub_00000001405EDCB0(reinterpret_cast<Registry*>(tSelection), reinterpret_cast<SelectionWidget_1405EDCB0*>(pWidget),
                             static_cast<SelectionWidget_1405EDCB0*>(pHandle));
        pShown = pWidget;
    }
};
bool sub_0000000140C71960(Widget* pPanel, Event_140C70AC0* pEvent);   // 0x0000000140C71960
void sub_0000000140C9BB20(void* pHistory);   // 0x0000000140C9BB20
void sub_0000000140C720D0(Widget* pPanel);   // 0x0000000140C720D0
// iblis: differs the original hands over the panel here (mov rcx, rbx before the call)
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
// Declared with int: the code tests bit 15 in the whole return register, as the recorded callers have it.
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nKey);   // 0x000000014154EE88

inline bool OnInput_140C70AC0(Widget* pPanel, Event_140C70AC0* pEvent)
{
    if (!pPanel->selected)
        return false;
    Input_140C70AC0* pInput = pEvent->pInput;
    bool bHandled = false;
    if (pEvent->nEvent == HashName("KeyDown") && (GetKeyState(0x11) & 0x8000))
    {
        if (pInput->nButton == 0x5A)
        {
            sub_0000000140C9BB20(pPanel->selected);
            bHandled = true;
        }
    }
    else if (pEvent->nEvent == HashName("ControllerActionBegin"))
    {
        if (pInput->nButton == 22)
        {
            if (g_0000000141E076A8->group->pActive == pPanel)
            {
                sub_0000000140C720D0(pPanel);
                bHandled = true;
            }
        }
        else if (pInput->nButton == 21)
        {
            g_0000000141E076A8->group->Show(pPanel);
            bHandled = true;
        }
        if (pInput->nButton == 1)
        {
            sub_0000000140C9BB20(pPanel->selected);
            bHandled = true;
        }
    }
    if (bHandled && g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
    return bHandled;
}

// 0x0000000140C70AC0
void sub_0000000140C70AC0(Widget* pPanel, Event_140C70AC0* pEvent)
{
    bool bHandled;
    const unsigned long long nDetails = HashName("LootFilterRuleDetailsPanelMessage");
    if (pEvent->nTarget == nDetails)
        bHandled = sub_0000000140C71960(pPanel, pEvent);
    else if (pEvent->nTarget == HashName("InputMessage"))
        bHandled = OnInput_140C70AC0(pPanel, pEvent);
    else
        bHandled = false;
    if (!bHandled)
        sub_00000001405F7FA0(pPanel, pEvent);
}
