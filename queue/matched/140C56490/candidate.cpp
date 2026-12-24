unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0

struct ActionData_140C56490
{
    char unk0x00[0x10];
    int nRepeat;                            // 0x10
};

struct Message_140C56490
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140C56490* pData;            // 0x10
};

struct Child_140C4C190;

struct Panel_140C56490
{
    char unk0x000[0x544];
    int nIndex;                             // 0x544
    char unk0x548[0x870 - 0x548];
    Child_140C4C190** ppChildren;           // 0x870
};

struct PanelGroup_140C56490
{
    char unk0x000[0x190];
    Panel_140C56490* selected;              // 0x190
};

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup_140C56490* group;            // 0xD0
};
extern UI* g_0000000141E076A8;    // 0x0000000141E076A8

void sub_00000001405FDE30(Child_140C4C190* pChild);              // 0x00000001405FDE30
void sub_00000001405FDF10(Child_140C4C190* pChild, bool bValue); // 0x00000001405FDF10
void sub_0000000140643370(Panel_140C56490* pThis, Message_140C56490* pMessage);   // 0x0000000140643370
// iblis: differs this unit declares it on its own view of the same types

// On a ControllerActionBegin input message with nothing pending, the selected panel activates its current
// child and marks the UI pending; anything else goes to the base handler.
// 0x0000000140C56490
// non-original: an unused third parameter, as message handlers take, which gives the original's register choice
void sub_0000000140C56490(Panel_140C56490* pThis, Message_140C56490* pMessage, void* /*pUnused*/)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        UI* pUI = g_0000000141E076A8;
        if ((!pUI || !pUI->pending)
            && pMessage->pData->nRepeat == 0
            && pUI->group->selected == pThis)
        {
            Child_140C4C190* pChild = pThis->ppChildren[pThis->nIndex];
            if (pChild)
            {
                sub_00000001405FDE30(pChild);
                sub_00000001405FDF10(pChild, true);
                if (g_0000000141E076A8)
                    g_0000000141E076A8->pending = true;
                return;
            }
        }
    }
    sub_0000000140643370(pThis, pMessage);
}
