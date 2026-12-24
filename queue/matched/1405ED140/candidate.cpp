// The group's input: a mouse button takes the selection away, an arrow key, Tab or the controller's directions move it.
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
struct Screen_1405FEBE0;
struct Widget_1405FEBE0;
struct Widget
{
    char pad00[0x51];
    bool visible;                           // 0x51
    char pad52[0x160 - 0x52];
    Widget_1405FEBE0* handle;               // 0x160
};
struct Group_1405ED140
{
    char pad000[0x188];
    Widget* p188;                           // 0x188
};
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
    char padB9[0xD0 - 0xB9];
    Group_1405ED140* group;                         // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern "C" __declspec(dllimport) short __stdcall GetKeyState(int nKey);   // 0x000000014154EE88
// iblis: differs short, as Windows declares it: the test of its top bit depends on it here
struct Input_1405ED140
{
    char pad00[0x10];
    int nKey;                               // 0x10
    int nState;                             // 0x14
};
struct Event_1405ED140
{
    void* pSource;                          // 0x00
    unsigned long long nEvent;              // 0x08
    const Input_1405ED140* pInput;                  // 0x10
};
struct Target_1405ED140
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
    virtual void Move(int nDirection);      // +0x60
    virtual void Select();                  // +0x68
    virtual void Deselect();                // +0x70
};
struct Controller_1405ED140
{
    char pad000[0x168];
    bool b168;                              // 0x168
    Target_1405ED140* pNext;                        // 0x170
    Target_1405ED140* pLast;                        // 0x178
    char tRegistry[0x10];                   // 0x180
    Target_1405ED140* pTarget;                      // 0x190
    Widget* pActive;                        // 0x198

    void Switch()
    {
        if (!g_0000000141E076A8 || !g_0000000141E076A8->pending)
            return;
        Target_1405ED140* pTo = pNext;
        Target_1405ED140* pFrom = pLast;
        if (b168)
        {
            pNext = nullptr;
            pLast = nullptr;
            if (pFrom)
                pFrom->Deselect();
            if (pTo)
                pTo->Select();
        }
        pNext = nullptr;
        pLast = nullptr;
    }
};
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
struct Controller_1405ED7E0;
void sub_00000001405ED7E0(Controller_1405ED7E0* pThis, int nButton);   // 0x00000001405ED7E0
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0
inline int GetDirection_1405ED140(const Event_1405ED140* pEvent)
{
    const Input_1405ED140* pInput = pEvent->pInput;
    if (pEvent->nEvent == HashName("KeyDown"))
    {
        switch (pInput->nKey)
        {
        case 9:
            return (GetKeyState(0x10) & 0x8000) ? 5 : 4;
        case 0x25:
            return 2;
        case 0x26:
            return 0;
        case 0x27:
            return 3;
        case 0x28:
            return 1;
        }
    }
    else if (pEvent->nEvent == HashName("ControllerActionBegin"))
    {
        if (!g_0000000141DEBB2D && pInput->nState != 3)
        {
            switch (pInput->nKey)
            {
            case 0xF:
                return 0;
            case 0x10:
                return 1;
            case 0x11:
                return 2;
            case 0x12:
                return 3;
            }
        }
    }
    return -1;
}

// 0x00000001405ED140
void sub_00000001405ED140(Controller_1405ED140* pThis, const Event_1405ED140* pEvent)
{
    switch (pEvent->nEvent)
    {
    case 0x02D5172CAC7C938Cull:   // RightMouseButtonDown
    case 0x603DF8041FE5534Dull:   // RightMouseButtonUp
    case 0xB9DE53B4AD0A6606ull:   // LeftMouseButtonUp
    case 0xBDF8DAFF2E44666Full:   // LeftMouseButtonDown
        sub_00000001405ED370(pThis, true);
    }
    const int nDirection = GetDirection_1405ED140(pEvent);
    if (nDirection != -1)
    {
        if (pThis->pTarget)
            pThis->pTarget->Move(nDirection);
        else if (Widget* pActive = pThis->pActive)
        {
            if (pActive->visible)
            {
                if (g_0000000141E076A8->group->p188 == pActive && (nDirection == 2 || nDirection == 3))
                    sub_00000001405ED7E0(reinterpret_cast<Controller_1405ED7E0*>(pThis), nDirection);
                else
                {
                    Widget_1405FEBE0* pSelected = pActive->handle;
                    if (!pSelected)
                        pSelected = sub_00000001405FEBE0(reinterpret_cast<Screen_1405FEBE0*>(pActive));
                    pActive->handle = pSelected;
                    sub_00000001405EDCB0(reinterpret_cast<Registry*>(pThis->tRegistry), reinterpret_cast<SelectionWidget_1405EDCB0*>(pActive), reinterpret_cast<SelectionWidget_1405EDCB0*>(pSelected));
                    pThis->pActive = pActive;
                }
            }
        }
    }
    pThis->Switch();
}
