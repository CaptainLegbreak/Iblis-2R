// 0x1400649B0's body, in the unit because link-time code generation knew what it does with its arguments and registers
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
namespace callee_1400649B0 { namespace {
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x00000001400649B0
__declspec(noinline) unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
} }
__forceinline unsigned long long call_1400649B0(const char* a0, unsigned long long a1) { return (unsigned long long)callee_1400649B0::sub_00000001400649B0(a0, a1); }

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

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;    // 0x0000000141EF6910

struct Control
{
    char pad000[0x57A];
    bool inactive;                      // 0x57A
};

struct Widget;
void sub_0000000140675550(Widget* pThis, Message_140CC74C0* pMessage);   // 0x0000000140675550
// iblis: differs the base handler's message, seen here with its third word as the input action's data
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Panel_140D4B220
{
    char pad000[0x1A8];
    Control* pButton;                   // 0x1A8

    void sub_0000000140D4B350();   // 0x0000000140D4B350
    void sub_0000000140D4B220(Message_140CC74C0* pMessage);
};

// A confirm panel: its "Confirm" message, Enter (key 13) or controller button 9 (when the UI is not already busy
// and the button is active) runs the confirm action; every message also goes to the base handler.
// 0x0000000140D4B220
void Panel_140D4B220::sub_0000000140D4B220(Message_140CC74C0* pMessage)
{
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pMessage->nAction) pNone = 0; else pNone = (void*)(pMessage->nAction); if (pNone) { _ReadWriteBarrier(); } }

    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
    {
        if (pMessage->nTarget == 0xf4128a1af2e23199ull
            && pMessage->nAction == call_1400649B0("onfirm", 0xaf63fe4c86022652ull))
            sub_0000000140D4B350();
    }
    else
    {
        ActionData_140CC74C0* pData = pMessage->pData;
        bool bAct;
        if (!g_0000000141EBE4B7)
            bAct = pMessage->nAction == call_1400649B0("eyDown", 0xaf64064c860233eaull)
                && (!g_0000000141EF6910 || !g_0000000141EF6910->pending) && pData->nRepeat == 0xD;
        else
            bAct = pMessage->nAction == call_1400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && (!g_0000000141EF6910 || !g_0000000141EF6910->pending) && pData->nRepeat == 9;
        if (bAct && !pButton->inactive)
        {
            sub_0000000140D4B350();
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
        }
    }
    sub_0000000140675550((Widget*)this, pMessage);
}
