// iblis: std:c++17
// The imbue panel's messages: confirming, closing, and clicks, keys or controller buttons that it takes as its own.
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
struct Point
{
    int x;
    int y;
};
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    struct Group_1401A3770* group;                  // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual bool Contains(Point tPoint);    // +0x40
};
struct Group_1401A3770
{
    char pad000[0x170];
    Widget* pTop;                           // 0x170
};
struct Input_1401A3770
{
    int nBinding;                           // 0x00
    int x;                                  // 0x04
    int y;                                  // 0x08
    int nC;                                 // 0x0C
    int nButton;                            // 0x10

    Point GetPosition() const { return {x, y}; }
};
struct Event_1401A3770
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    Input_1401A3770* pInput;                        // 0x10
};
void sub_00000001401A3940();   // 0x00000001401A3940
void sub_00000001401A2C30();   // 0x00000001401A2C30
struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pObject);   // 0x000000014066E600
int sub_000000014015FE80();   // 0x000000014015FE80
const char* sub_00000001400A0720(int);   // 0x00000001400A0720
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0

inline Widget* FindOpen_1401A3770(int nPanel)
{
    return g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, sub_00000001400A0720(nPanel)) : nullptr;
}
inline bool OnClick_1401A3770(Widget* pPanel, Input_1401A3770* pInput)
{
    if (pPanel->Contains({pInput->x, pInput->y}))
        return false;
    return g_0000000141EF6910->group->pTop != FindOpen_1401A3770(1);
}

// 0x00000001401A3770
void sub_00000001401A3770(Widget* pPanel, Event_1401A3770* pEvent)
{
    bool bHandled = false;
    const unsigned long long nPanelMessage = HashName("ImbueItemPanelMessage");
    if (pEvent->nTarget == nPanelMessage)
    {
        switch (pEvent->nEvent)
        {
        case 0x5E8250FB85D64C23ULL:         // "Close"
            sub_00000001401A2C30();
            bHandled = true;
            break;
        case 0xB85774DC5D18FF0FULL:         // "Confirm"
            sub_00000001401A3940();
            bHandled = true;
            break;
        }
    }
    else if (pEvent->nTarget == HashName("InputMessage"))
    {
        Input_1401A3770* pInput = pEvent->pInput;
        switch (pEvent->nEvent)
        {
        case 0x02D5172CAC7C938CULL:         // "RightMouseButtonDown"
        case 0xBDF8DAFF2E44666FULL:         // "LeftMouseButtonDown"
            bHandled = OnClick_1401A3770(pPanel, pInput);
            break;
        case 0x1E439768F7DD4594ULL:         // "ControllerActionBegin"
            if (!(g_0000000141EF6910 && g_0000000141EF6910->pending))
            {
                switch (pInput->nButton)
                {
                case 5:
                    sub_000000014066E600(reinterpret_cast<Object_140CC84C0*>(pPanel));
                    bHandled = true;
                    break;
                case 23:
                    if (sub_000000014015FE80() != 5)
                    {
                        sub_00000001401A2C30();
                        bHandled = true;
                    }
                    break;
                }
            }
            break;
        case 0x4969A1819CF7201AULL:         // "BindingDown"
            if (pInput->nBinding == 0x3B || (pInput->nBinding >= 0x3F && pInput->nBinding <= 0x42))
                bHandled = true;
            break;
        }
    }
    if (bHandled)
    {
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
    }
    else
        sub_00000001406678E0(pPanel, pEvent);
}
