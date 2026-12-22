unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Child_140CC74C0;
void sub_000000014066D770(Child_140CC74C0* pChild);   // 0x000000014066D770
void sub_000000014066D850(Child_140CC74C0* pChild, bool bValue);   // 0x000000014066D850

struct ActionData_140CB4860
{
    char aUnk00[0x10];
    int nState;                             // 0x10
};
struct Message_140CB4860
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140CB4860* pData;            // 0x10
};
struct Widget_140CB4860;
void sub_00000001406B2B60(Widget_140CB4860* pThis, Message_140CB4860* pMessage);   // 0x00000001406B2B60
struct Group_140CB4860
{
    char aUnk00[0x190];
    Widget_140CB4860* context;              // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                          // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140CB4860* group;                 // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
struct Widget_140CB4860
{
    char aUnk00[0x890];
    Child_140CC74C0* pChild;                // 0x890
    char aUnk898[0x8B8 - 0x898];
    int nLock;                              // 0x8B8
};

// Input handler: a controller action that begins while this widget holds the UI's focus, unlocked and not yet
// pending, refreshes the child, marks it and consumes the input. Anything else goes to the base handler.
// 0x0000000140CB4860
void sub_0000000140CB4860(Widget_140CB4860* pThis, Message_140CB4860* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        UI* pUI = g_0000000141EF6910;
        if ((!pUI || !pUI->pending) && !pMessage->pData->nState && pUI->group->context == pThis && !pThis->nLock)
        {
            Child_140CC74C0* pChild = pThis->pChild;
            sub_000000014066D770(pChild);
            sub_000000014066D850(pChild, true);
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
    }
    sub_00000001406B2B60(pThis, pMessage);
}
