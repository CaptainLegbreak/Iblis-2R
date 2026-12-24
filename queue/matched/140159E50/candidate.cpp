// 0x14005FAB0's body, in the unit because link-time code generation knew what it does with its arguments and registers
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

struct Widget;
void sub_0000000140164A50(int nValue);   // 0x0000000140164A50
void sub_0000000140605CA0(Widget* pThis, Message_140C4C190* pMessage);   // 0x0000000140605CA0
// iblis: differs the base handler's message, seen here with its third word as the input action's data

// The death modal: Continue, or a controller action (the first press or buttons 9, 10 and 23), calls 0x140164A50(0);
// either way the UI is then marked pending. Other messages go to the base handler.
// 0x0000000140159E50
void sub_0000000140159E50(Widget* pThis, Message_140C4C190* pMessage)
{
    if (pMessage->nTarget == call_14005FAB0("ouDiedModalMessage", 0xaf64144c86024bb4ull)
        && pMessage->nAction == call_14005FAB0("ontinue", 0xaf63fe4c86022652ull))
    {
        sub_0000000140164A50(0);
    }
    else if (pMessage->nTarget == call_14005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == call_14005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        switch (pMessage->pData->nRepeat)
        {
        case 0:
        case 9:
        case 10:
        case 23:
            sub_0000000140164A50(0);
            break;
        }
    }
    else
    {
        sub_0000000140605CA0(pThis, pMessage);
        return;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}
