unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0

struct ActionData_140CD1510
{
    char unk0x00[0x10];
    int nRepeat;                            // 0x10
};

struct Message_140CD1510
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    ActionData_140CD1510* pData;            // 0x10
};

struct Child_140CC74C0;

struct Panel_140CD1510
{
    char unk0x000[0x544];
    int nIndex;                             // 0x544
    char unk0x548[0x870 - 0x548];
    Child_140CC74C0** ppChildren;           // 0x870
};

struct PanelGroup_140CD1510
{
    char unk0x000[0x190];
    Panel_140CD1510* selected;              // 0x190
};

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
    char unk0xB9[0xD0 - 0xB9];
    PanelGroup_140CD1510* group;            // 0xD0
};
extern UI* g_0000000141EF6910;    // 0x0000000141EF6910

void sub_000000014066D770(Child_140CC74C0* pChild);              // 0x000000014066D770
void sub_000000014066D850(Child_140CC74C0* pChild, bool bValue); // 0x000000014066D850
void sub_00000001406B2B60(Panel_140CD1510* pThis, Message_140CD1510* pMessage);   // 0x00000001406B2B60
// iblis: differs this unit declares it on its own view of the same types

// On a ControllerActionBegin input message with nothing pending, the selected panel activates its current
// child and marks the UI pending; anything else goes to the base handler.
// 0x0000000140CD1510
// non-original: an unused third parameter, as message handlers take, which gives the original's register choice
void sub_0000000140CD1510(Panel_140CD1510* pThis, Message_140CD1510* pMessage, void* /*pUnused*/)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        UI* pUI = g_0000000141EF6910;
        if ((!pUI || !pUI->pending)
            && pMessage->pData->nRepeat == 0
            && pUI->group->selected == pThis)
        {
            Child_140CC74C0* pChild = pThis->ppChildren[pThis->nIndex];
            if (pChild)
            {
                sub_000000014066D770(pChild);
                sub_000000014066D850(pChild, true);
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            }
        }
    }
    sub_00000001406B2B60(pThis, pMessage);
}
