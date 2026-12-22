unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nVirtKey);

struct Message_1401F6AC0
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Input_14065CAA0
{
    char pad0x00[0x10];
    int nKey;                               // 0x10
    int nState;                             // 0x14
};
struct Focus_14065CAA0
{
    char pad0x00[0x188];
    void* pCurrent;                         // 0x188
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_14065CAA0* group;                // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern bool g_0000000141EDADCD;   // 0x0000000141EDADCD

struct Widget
{
    char unk0x00[0x51];
    bool visible;                               // 0x51
    char unk0x52[0x160 - 0x52];
    void* pRelated;                             // 0x160
};
void* sub_000000014066E520(Widget* pWidget);   // 0x000000014066E520
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct Navigator_14065CAA0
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
    virtual void Slot11();
    virtual void Move(int nDirection);
    virtual void Release();
    virtual void Cancel();
};
struct Controller_14065D1A0
{
    char unk0x000[0x168];
    bool bHeld;                             // 0x168
    char unk0x169[7];
    Navigator_14065CAA0* pPressed;          // 0x170
    Navigator_14065CAA0* pHover;            // 0x178
    char tRegistry[0x10];                   // 0x180
    Navigator_14065CAA0* pNavigator;        // 0x190
    Widget* pFocused;                       // 0x198
};
void sub_000000014065CCD0(void* pThis, bool bValue);   // 0x000000014065CCD0
void sub_000000014065D1A0(Controller_14065D1A0* pThis, int nButton);   // 0x000000014065D1A0

// Moves the focus with the keyboard (tab, arrows) or the controller's direction buttons: through the panel's navigator
// when it has one, otherwise from the focused widget. Once the UI has taken the input, it drops the pressed and
// hovered widgets.
// 0x000000014065CAA0
void sub_000000014065CAA0(Controller_14065D1A0* pThis, Message_1401F6AC0* pMessage)
{
    if (pMessage->action == 0x02d5172cac7c938cull || pMessage->action == 0x603df8041fe5534dull
        || pMessage->action == 0xb9de53b4ad0a6606ull || pMessage->action == 0xbdf8daff2e44666full)
        sub_000000014065CCD0(pThis, true);
    Input_14065CAA0* pInput = (Input_14065CAA0*)pMessage->data;
    unsigned long long nAction = pMessage->action;
    int nDirection;
    if (nAction == sub_00000001400649B0("eyDown", 0xaf64064c860233eaull))
    {
        switch (pInput->nKey)
        {
        case 9:
            nDirection = (GetKeyState(0x10) & 0x8000) ? 5 : 4;
            break;
        case 0x25:
            nDirection = 2;
            break;
        case 0x26:
            nDirection = 0;
            break;
        case 0x27:
            nDirection = 3;
            break;
        case 0x28:
            nDirection = 1;
            break;
        default:
            goto done;
        }
    }
    else if (nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && !g_0000000141EDADCD && pInput->nState != 3)
    {
        switch (pInput->nKey)
        {
        case 0xF:
            nDirection = 0;
            break;
        case 0x10:
            nDirection = 1;
            break;
        case 0x11:
            nDirection = 2;
            break;
        case 0x12:
            nDirection = 3;
            break;
        default:
            goto done;
        }
    }
    else
    {
        goto done;
    }
    if (pThis->pNavigator)
    {
        pThis->pNavigator->Move(nDirection);
    }
    else
    {
        Widget* pFocused = pThis->pFocused;
        if (pFocused && pFocused->visible)
        {
            if (g_0000000141EF6910->group->pCurrent == pFocused && (unsigned int)(nDirection - 2) <= 1)
            {
                sub_000000014065D1A0(pThis, nDirection);
            }
            else
            {
                void* pRelated = pFocused->pRelated;
                if (!pRelated)
                    pRelated = sub_000000014066E520(pFocused);
                pFocused->pRelated = pRelated;
                sub_000000014065D670((Registry*)pThis->tRegistry, (SelectionWidget_14065D670*)pFocused, (SelectionWidget_14065D670*)pRelated);
                pThis->pFocused = pFocused;
            }
        }
    }
done:
    if (g_0000000141EF6910 && g_0000000141EF6910->pending)
    {
        Navigator_14065CAA0* pPressed = pThis->pPressed;
        Navigator_14065CAA0* pHover = pThis->pHover;
        if (pThis->bHeld)
        {
            pThis->pPressed = nullptr;
            pThis->pHover = nullptr;
            if (pHover)
                pHover->Cancel();
            if (pPressed)
                pPressed->Release();
        }
        pThis->pPressed = nullptr;
        pThis->pHover = nullptr;
    }
}
