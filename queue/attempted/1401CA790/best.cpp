unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct BindingPanel_1401CA790;
struct Focus_1401CA790
{
    char aUnknown000[0x178];
    BindingPanel_1401CA790* pUnderMouse;    // 0x178
};
struct UI
{
    char aUnknown000[0xB8];
    bool pending;                           // 0x0B8
    char aUnknown0B9[0xD0 - 0xB9];
    Focus_1401CA790* group;                 // 0x0D0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Message_1401CA790
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    int* pKey;                              // 0x10
};

struct BindingPanel_1401CA790
{
    char aUnknown000[0xA88];
    int nState;                             // 0xA88
    char aUnknownA8C[0xC94 - 0xA8C];
    int nSlot;                              // 0xC94
    bool bHeld;                             // 0xC98
};

bool sub_00000001401CAE50(BindingPanel_1401CA790* pPanel, int nSlot);   // 0x00000001401CAE50
void* sub_0000000140673A30(void* pThis, unsigned long long* pTypeId);   // 0x0000000140673A30
void* sub_000000014066D900(void* pThis, unsigned long long* pTypeId);   // 0x000000014066D900

// Keys 0x0E-0x15 bind slots 0-7 and keys 0x2E-0x35 slots 8-15; anything else has no slot.
inline int SlotOf_1401CA790(int nKey)
{
    if ((unsigned)(nKey - 0xe) <= 7)
        return nKey - 0xe;
    if ((unsigned)(nKey - 0x2e) <= 7)
        return nKey - 0x26;
    return -1;
}

// A binding key pressed over the idle panel starts binding that slot; while capturing (state 3), pressing or
// releasing the slot's own key toggles its held flag. Input it does not take goes to the base handlers.
// 0x00000001401CA790
void sub_00000001401CA790(BindingPanel_1401CA790* pPanel, Message_1401CA790* pMessage)
{
    bool bHandled = false;
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        unsigned long long nDown = sub_00000001400649B0("indingDown", 0xaf63ff4c86022805ull);
        if (pPanel->nState == 0 && pMessage->nEvent == nDown)
        {
            if (g_0000000141EF6910->group->pUnderMouse == pPanel)
            {
                if (sub_00000001401CAE50(pPanel, SlotOf_1401CA790(*pMessage->pKey)) && g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            }
        }
        if (pPanel->nState == 3)
        {
            if (pMessage->nEvent == nDown || pMessage->nEvent == sub_00000001400649B0("indingUp", 0xaf63ff4c86022805ull))
            {
                if (pPanel->nSlot == SlotOf_1401CA790(*pMessage->pKey))
                {
                    pPanel->bHeld = !pPanel->bHeld;
                    bHandled = true;
                }
            }
            if (g_0000000141EF6910->group->pUnderMouse == pPanel || bHandled)
                return;
        }
    }
    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
        sub_0000000140673A30(pPanel, &pMessage->nTarget);
    else
        sub_000000014066D900(pPanel, &pMessage->nTarget);
}
