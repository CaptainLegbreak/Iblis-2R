// The loot filter's rule details: their own messages, and undoing with Ctrl+Z or the controller, whose buttons also move
// between the parts of the panel.
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    struct Group_140CF1600* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget;
struct Input_140CF1600
{
    char pad00[0x10];
    int nButton;                            // 0x10
};
struct Event_140CF1600
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    Input_140CF1600* pInput;                        // 0x10
};
struct Widget
{
    char pad00[0x160];
    void* handle;                           // 0x160
    void* selected;                         // 0x168
};
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
struct Group_140CF1600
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
            pHandle = sub_000000014066E520(reinterpret_cast<Screen_14066E520*>(pWidget));
        pWidget->handle = pHandle;
        sub_000000014065D670(reinterpret_cast<Registry*>(tSelection), reinterpret_cast<SelectionWidget_14065D670*>(pWidget),
                             static_cast<SelectionWidget_14065D670*>(pHandle));
        pShown = pWidget;
    }
};
bool sub_0000000140CF2520(Widget* pPanel, Event_140CF1600* pEvent);   // 0x0000000140CF2520
void sub_0000000140D1E730(void* pHistory);   // 0x0000000140D1E730
void sub_0000000140CF2A30();   // 0x0000000140CF2A30
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
// Declared with int: the code tests bit 15 in the whole return register, as the recorded callers have it.
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nKey);   // 0x00000001415DCE88

inline bool OnInput_140CF1600(Widget* pPanel, Event_140CF1600* pEvent)
{
    if (!pPanel->selected)
        return false;
    Input_140CF1600* pInput = pEvent->pInput;
    bool bHandled = false;
    if (pEvent->nEvent == HashName("KeyDown") && (GetKeyState(0x11) & 0x8000))
    {
        if (pInput->nButton == 0x5A)
        {
            sub_0000000140D1E730(pPanel->selected);
            bHandled = true;
        }
    }
    else if (pEvent->nEvent == HashName("ControllerActionBegin"))
    {
        if (pInput->nButton == 22)
        {
            if (g_0000000141EF6910->group->pActive == pPanel)
            {
                sub_0000000140CF2A30();
                bHandled = true;
            }
        }
        else if (pInput->nButton == 21)
        {
            g_0000000141EF6910->group->Show(pPanel);
            bHandled = true;
        }
        if (pInput->nButton == 1)
        {
            sub_0000000140D1E730(pPanel->selected);
            bHandled = true;
        }
    }
    if (bHandled && g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
    return bHandled;
}

// 0x0000000140CF1600
void sub_0000000140CF1600(Widget* pPanel, Event_140CF1600* pEvent)
{
    bool bHandled;
    const unsigned long long nDetails = HashName("LootFilterRuleDetailsPanelMessage");
    if (pEvent->nTarget == nDetails)
        bHandled = sub_0000000140CF2520(pPanel, pEvent);
    else if (pEvent->nTarget == HashName("InputMessage"))
        bHandled = OnInput_140CF1600(pPanel, pEvent);
    else
        bHandled = false;
    if (!bHandled)
        sub_00000001406678E0(pPanel, pEvent);
}
