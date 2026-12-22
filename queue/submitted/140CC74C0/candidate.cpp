unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0

struct ActionData_140CC74C0
{
    char unk0x00[0x10];
    int nRepeat;                            // 0x10
};

struct Message_140CC74C0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140CC74C0* pData;            // 0x10
};

struct Child_140CC74C0
{
    char unk0x000[0x57A];
    bool bBusy;                             // 0x57A
};

struct Panel_140CC74C0
{
    char unk0x000[0x588];
    Child_140CC74C0* pChild;                // 0x588
};

struct PanelGroup_140CC74C0
{
    char unk0x000[0x190];
    Panel_140CC74C0* selected;              // 0x190
};

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup_140CC74C0* group;            // 0xD0
};
extern UI* g_0000000141EF6910;    // 0x0000000141EF6910

void sub_000000014066D770(Child_140CC74C0* pChild);              // 0x000000014066D770
void sub_000000014066D850(Child_140CC74C0* pChild, bool bValue); // 0x000000014066D850
void* sub_0000000140673A30(void* pThis, unsigned long long* pMessage);  // 0x0000000140673A30

// On the first ControllerActionBegin input message, while the UI has nothing pending, a selected panel
// activates its child (unless the child is busy); every message then goes to the base handler.
// 0x0000000140CC74C0
void sub_0000000140CC74C0(Panel_140CC74C0* pThis, Message_140CC74C0* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
        && (!g_0000000141EF6910 || !g_0000000141EF6910->pending)
        && pMessage->pData->nRepeat == 0)
    {
        Child_140CC74C0* pChild = pThis->pChild;
        if (pChild && !pChild->bBusy && g_0000000141EF6910->group->selected == pThis)
        {
            sub_000000014066D770(pChild);
            sub_000000014066D850(pChild, true);
        }
    }
    sub_0000000140673A30(pThis, &pMessage->nTarget);
}
