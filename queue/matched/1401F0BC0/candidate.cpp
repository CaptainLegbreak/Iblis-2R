// The panel's own messages: opening and closing it, and the controller's buttons for it.
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_1401F0BC0
{
    Initializer_1401F0BC0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD9 - 0xB9];
    bool bD9;                            // 0xD9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Input_1401F0BC0
{
    char pad00[0x10];
    int nButton;                            // 0x10
    char pad14[0x19 - 0x14];
    bool bPressed;                          // 0x19
};
struct Event_1401F0BC0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    Input_1401F0BC0* pInput;                        // 0x10
};
struct Widget
{
    char pad00[0x50];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[0x168 - 0x52];
    Widget* selected;                       // 0x168
};
struct Panel_1401F0F40;
void sub_00000001401F0F40(Panel_1401F0F40* pThis);   // 0x00000001401F0F40
void sub_00000001401F0DC0(Widget* pPanel);   // 0x00000001401F0DC0
void sub_00000001401F1440(Widget* pPanel);   // 0x00000001401F1440
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

inline bool IsShown_1401F0BC0(Widget* pWidget)
{
    return pWidget && pWidget->visible && pWidget->active;
}

// 0x00000001401F0BC0
void sub_00000001401F0BC0(Widget* pPanel, Event_1401F0BC0* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0xd181915e6d3d5bf7ull:
        switch (pEvent->nEvent)
        {
        case 0xf56998949bdf6b33ull:
            sub_00000001401F0F40(reinterpret_cast<Panel_1401F0F40*>(pPanel));
            break;
        case 0x27976e94b05c6970ull:
            sub_00000001401F0DC0(pPanel);
            break;
        }
        return;
    case 0x4ae067c6248b6042ull:
        if (pEvent->nEvent == 0x1e439768f7dd4594ull && !(g_0000000141EF6910 && g_0000000141EF6910->pending))
        {
            Input_1401F0BC0* pInput = pEvent->pInput;
            switch (pInput->nButton)
            {
            case 0:
                if (!IsShown_1401F0BC0(pPanel->selected))
                    break;
                sub_00000001401F1440(pPanel);
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            case 4:
                if (IsShown_1401F0BC0(pPanel->selected))
                {
                    if (pInput->bPressed)
                        sub_00000001401F0F40(reinterpret_cast<Panel_1401F0F40*>(pPanel));
                    else
                        sub_00000001401F1440(pPanel);
                }
                else
                {
                    if (!pInput->bPressed)
                        break;
                    static Initializer_1401F0BC0 s_tInit;
                    if (*reinterpret_cast<int*>(g_0000000141F8A0E0) || !g_0000000141EF6910 || !g_0000000141EF6910->bD9)
                        break;
                    sub_00000001401F0DC0(pPanel);
                }
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            case 23:
                if (!IsShown_1401F0BC0(pPanel->selected))
                    break;
                sub_00000001401F0F40(reinterpret_cast<Panel_1401F0F40*>(pPanel));
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            }
        }
        break;
    }
    sub_00000001406678E0(pPanel, pEvent);
}
