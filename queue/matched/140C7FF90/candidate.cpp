unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Child_140C4C190;
void sub_00000001405FDE30(Child_140C4C190* pChild);   // 0x00000001405FDE30
void sub_00000001405FDF10(Child_140C4C190* pChild, bool bValue);   // 0x00000001405FDF10
struct Object_140C80570;
void sub_0000000140C80570(Object_140C80570* pObject);   // 0x0000000140C80570

struct ActionData_140C7FF90
{
    char aUnk00[0x10];
    int nButton;                            // 0x10
};
struct Message_140C38070
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140C7FF90* pData;            // 0x10
};
struct Widget_140C38070;
void sub_0000000140643370(Widget_140C38070* pThis, Message_140C38070* pMessage);   // 0x0000000140643370
struct Group_140C7FF90
{
    char aUnk00[0x190];
    Widget_140C38070* selected;             // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140C7FF90* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget_140C38070
{
    char aUnk00[0x308];
    int nConfirmButton;                     // 0x308
    char aUnk30C[0x850 - 0x30C];
    Child_140C4C190* pConfirm;              // 0x850
    char aUnk858[0x860 - 0x858];
    Child_140C4C190* pCancel;               // 0x860
};

__forceinline void Press(Child_140C4C190* pChild)
{
    sub_00000001405FDE30(pChild);
    sub_00000001405FDF10(pChild, true);
}

// Input handler: while this panel is the selected one and no input is pending, a controller button that begins
// presses the cancel button (button 2, then closes) or the confirm button (its configured button) and consumes the
// input. Anything else goes to the base handler.
// 0x0000000140C7FF90
void sub_0000000140C7FF90(Widget_140C38070* pThis, Message_140C38070* pMessage)
{
    UI* pUI = g_0000000141E076A8;
    if (pUI->group->selected == pThis
        && pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && !pUI->pending)
    {
        int nButton = pMessage->pData->nButton;
        if (nButton == 2 && pThis->pCancel)
        {
            Press(pThis->pCancel);
            sub_0000000140C80570((Object_140C80570*)pThis);
        }
        else if (nButton == pThis->nConfirmButton && pThis->pConfirm)
        {
            Press(pThis->pConfirm);
        }
        else
        {
            sub_0000000140643370(pThis, pMessage);
            return;
        }
        if (g_0000000141E076A8)
            g_0000000141E076A8->pending = true;
        return;
    }
    sub_0000000140643370(pThis, pMessage);
}
