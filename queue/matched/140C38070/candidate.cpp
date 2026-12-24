unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Child_140C4C190;
void sub_00000001405FDE30(Child_140C4C190* pChild);   // 0x00000001405FDE30
void sub_00000001405FDF10(Child_140C4C190* pChild, bool bValue);   // 0x00000001405FDF10

struct ActionData_140C38070
{
    char aUnk00[0x10];
    int nState;                             // 0x10
};
struct Message_140C38070
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140C38070* pData;            // 0x10
};
struct Widget_140C38070;
void sub_0000000140643370(Widget_140C38070* pThis, Message_140C38070* pMessage);   // 0x0000000140643370
struct Group_140C38070
{
    char aUnk00[0x190];
    Widget_140C38070* context;              // 0x190
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                          // 0xB8
    char aUnkB9[0xD0 - 0xB9];
    Group_140C38070* group;                 // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
struct Widget_140C38070
{
    char aUnk00[0x890];
    Child_140C4C190* pChild;                // 0x890
    char aUnk898[0x8B8 - 0x898];
    int nLock;                              // 0x8B8
};

// Input handler: a controller action that begins while this widget holds the UI's focus, unlocked and not yet
// pending, refreshes the child, marks it and consumes the input. Anything else goes to the base handler.
// 0x0000000140C38070
void sub_0000000140C38070(Widget_140C38070* pThis, Message_140C38070* pMessage)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        UI* pUI = g_0000000141E076A8;
        if ((!pUI || !pUI->pending) && !pMessage->pData->nState && pUI->group->context == pThis && !pThis->nLock)
        {
            Child_140C4C190* pChild = pThis->pChild;
            sub_00000001405FDE30(pChild);
            sub_00000001405FDF10(pChild, true);
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
    }
    sub_0000000140643370(pThis, pMessage);
}
