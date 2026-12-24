// 0x14005FAB0's body, in the unit because link-time code generation knew what it does with its arguments and registers
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
namespace callee_14005FAB0 { namespace {
// FNV-1a over a NUL-terminated string, continuing from the given hash.

// 0x000000014005FAB0
__declspec(noinline) unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
} }
__forceinline unsigned long long call_14005FAB0(const char* a0, unsigned long long a1) { return (unsigned long long)callee_14005FAB0::sub_000000014005FAB0(a0, a1); }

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

struct UI
{
    char unk0x00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141E076A8;    // 0x0000000141E076A8

struct Control
{
    char pad000[0x57A];
    bool inactive;                      // 0x57A
};

struct Widget;
void sub_0000000140605CA0(Widget* pThis, Message_140C4C190* pMessage);   // 0x0000000140605CA0
// iblis: differs the base handler's message, seen here with its third word as the input action's data
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Panel_140CC74A0
{
    char pad000[0x1A8];
    Control* pButton;                   // 0x1A8

    void sub_0000000140CC75D0();   // 0x0000000140CC75D0
    void sub_0000000140CC74A0(Message_140C4C190* pMessage);
};

// A confirm panel: its "Confirm" message, Enter (key 13) or controller button 9 (when the UI is not already busy
// and the button is active) runs the confirm action; every message also goes to the base handler.
// 0x0000000140CC74A0
void Panel_140CC74A0::sub_0000000140CC74A0(Message_140C4C190* pMessage)
{
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    { void* pNone; if (pMessage->nAction) pNone = 0; else pNone = (void*)(pMessage->nAction); if (pNone) { _ReadWriteBarrier(); } }

    if (pMessage->nTarget != 0x4ae067c6248b6042ull)
    {
        if (pMessage->nTarget == 0xf4128a1af2e23199ull
            && pMessage->nAction == call_14005FAB0("onfirm", 0xaf63fe4c86022652ull))
            sub_0000000140CC75D0();
    }
    else
    {
        ActionData_140C4C190* pData = pMessage->pData;
        bool bAct;
        if (!g_0000000141DCF25F)
            bAct = pMessage->nAction == call_14005FAB0("eyDown", 0xaf64064c860233eaull)
                && (!g_0000000141E076A8 || !g_0000000141E076A8->pending) && pData->nRepeat == 0xD;
        else
            bAct = pMessage->nAction == call_14005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && (!g_0000000141E076A8 || !g_0000000141E076A8->pending) && pData->nRepeat == 9;
        if (bAct && !pButton->inactive)
        {
            sub_0000000140CC75D0();
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
        }
    }
    sub_0000000140605CA0((Widget*)this, pMessage);
}
