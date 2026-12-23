unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Child_140CC74C0;
void sub_000000014066D770(Child_140CC74C0* pChild);   // 0x000000014066D770
void sub_000000014066D850(Child_140CC74C0* pChild, bool bValue);   // 0x000000014066D850
struct Object_140D02900;
void sub_0000000140D02900(Object_140D02900* pObject);   // 0x0000000140D02900

struct ActionData_140D02310
{
    char aUnk00[0x10];
    int nButton;                            // 0x10
};
struct Message_140CB4860
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140D02310* pData;            // 0x10
};
struct Widget_140CB4860;
void sub_00000001406B2B60(Widget_140CB4860* pThis, Message_140CB4860* pMessage);   // 0x00000001406B2B60
struct Group_140D02310
{
    char aUnk00[0x190];
    Widget_140CB4860* selected;             // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140D02310* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget_140CB4860
{
    char aUnk00[0x308];
    int nConfirmButton;                     // 0x308
    char aUnk30C[0x850 - 0x30C];
    Child_140CC74C0* pConfirm;              // 0x850
    char aUnk858[0x860 - 0x858];
    Child_140CC74C0* pCancel;               // 0x860
};

__forceinline void Press(Child_140CC74C0* pChild)
{
    sub_000000014066D770(pChild);
    sub_000000014066D850(pChild, true);
}

// Input handler: while this panel is the selected one and no input is pending, a controller button that begins
// presses the cancel button (button 2, then closes) or the confirm button (its configured button) and consumes the
// input. Anything else goes to the base handler.
// 0x0000000140D02310
void sub_0000000140D02310(Widget_140CB4860* pThis, Message_140CB4860* pMessage)
{
    UI* pUI = g_0000000141EF6910;
    if (pUI->group->selected == pThis
        && pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && !pUI->pending)
    {
        int nButton = pMessage->pData->nButton;
        if (nButton == 2 && pThis->pCancel)
        {
            Press(pThis->pCancel);
            sub_0000000140D02900((Object_140D02900*)pThis);
        }
        else if (nButton == pThis->nConfirmButton && pThis->pConfirm)
        {
            Press(pThis->pConfirm);
        }
        else
        {
            sub_00000001406B2B60(pThis, pMessage);
            return;
        }
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
        return;
    }
    sub_00000001406B2B60(pThis, pMessage);
}
