unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0

struct ActionData_140C4C190
{
    char unk0x00[0x10];
    int nRepeat;                            // 0x10
};

struct Message_140C4C190
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140C4C190* pData;            // 0x10
};

struct Child_140C4C190
{
    char unk0x000[0x57A];
    bool bBusy;                             // 0x57A
};

struct Panel_140C4C190
{
    char unk0x000[0x588];
    Child_140C4C190* pChild;                // 0x588
};

struct PanelGroup_140C4C190
{
    char unk0x000[0x190];
    Panel_140C4C190* selected;              // 0x190
};

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup_140C4C190* group;            // 0xD0
};
extern UI* g_0000000141E076A8;    // 0x0000000141E076A8

void sub_00000001405FDE30(Child_140C4C190* pChild);              // 0x00000001405FDE30
void sub_00000001405FDF10(Child_140C4C190* pChild, bool bValue); // 0x00000001405FDF10
void* sub_0000000140604180(void* pThis, unsigned long long* pMessage);  // 0x0000000140604180

// On the first ControllerActionBegin input message, while the UI has nothing pending, a selected panel
// activates its child (unless the child is busy); every message then goes to the base handler.
// 0x0000000140C4C190
void sub_0000000140C4C190(Panel_140C4C190* pThis, Message_140C4C190* pMessage)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && (!g_0000000141E076A8 || !g_0000000141E076A8->pending)
        && pMessage->pData->nRepeat == 0)
    {
        Child_140C4C190* pChild = pThis->pChild;
        if (pChild && !pChild->bBusy && g_0000000141E076A8->group->selected == pThis)
        {
            sub_00000001405FDE30(pChild);
            sub_00000001405FDF10(pChild, true);
        }
    }
    sub_0000000140604180(pThis, &pMessage->nTarget);
}
