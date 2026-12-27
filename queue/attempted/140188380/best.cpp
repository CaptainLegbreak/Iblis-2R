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

struct BindingPanel_140188380;
struct Focus_140188380
{
    char aUnknown000[0x178];
    BindingPanel_140188380* pUnderMouse;    // 0x178
};
struct UI
{
    char aUnknown000[0xB8];
    bool pending;                           // 0x0B8
    char aUnknown0B9[0xD0 - 0xB9];
    Focus_140188380* group;                 // 0x0D0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Message_140188380
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    int* pKey;                              // 0x10
};

struct BindingPanel_140188380
{
    char aUnknown000[0xA88];
    int nState;                             // 0xA88
    char aUnknownA8C[0xC94 - 0xA8C];
    int nSlot;                              // 0xC94
    bool bHeld;                             // 0xC98
};

bool sub_0000000140188A40(BindingPanel_140188380* pPanel, int nSlot);   // 0x0000000140188A40
void* sub_0000000140604180(void* pThis, unsigned long long* pTypeId);   // 0x0000000140604180
void* sub_00000001405FDFC0(void* pThis, unsigned long long* pTypeId);   // 0x00000001405FDFC0

// Keys 0x0E-0x15 bind slots 0-7 and keys 0x2E-0x35 slots 8-15; anything else has no slot.
inline int SlotOf_140188380(int nKey)
{
    if ((unsigned)(nKey - 0xe) <= 7)
        return nKey - 0xe;
    if ((unsigned)(nKey - 0x2e) <= 7)
        return nKey - 0x26;
    return -1;
}

// A binding key pressed over the idle panel starts binding that slot; while capturing (state 3), pressing or
// releasing the slot's own key toggles its held flag. Input it does not take goes to the base handlers.
// 0x0000000140188380
void sub_0000000140188380(BindingPanel_140188380* pPanel, Message_140188380* pMessage)
{
    bool bHandled = false;
    if (pMessage->nTarget == HashName("InputMessage"))
    {
        if (pMessage->nEvent == HashName("BindingDown") && pPanel->nState == 0)
        {
            if (g_0000000141E076A8->group->pUnderMouse == pPanel)
            {
                if (sub_0000000140188A40(pPanel, SlotOf_140188380(*pMessage->pKey)) && g_0000000141E076A8)
                    g_0000000141E076A8->pending = true;
                return;
            }
        }
        else if (pPanel->nState == 3)
        {
            if (pMessage->nEvent == HashName("BindingDown") || pMessage->nEvent == HashName("BindingUp"))
            {
                if (pPanel->nSlot == SlotOf_140188380(*pMessage->pKey))
                {
                    pPanel->bHeld = !pPanel->bHeld;
                    bHandled = true;
                }
            }
            if (g_0000000141E076A8->group->pUnderMouse == pPanel || bHandled)
                return;
        }
    }
    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
        sub_0000000140604180(pPanel, &pMessage->nTarget);
    else
        sub_00000001405FDFC0(pPanel, &pMessage->nTarget);
}
