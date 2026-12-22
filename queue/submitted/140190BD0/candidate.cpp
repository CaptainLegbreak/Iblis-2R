// 0x1400649B0's body, in the unit because link-time code generation knew what it does with its arguments and registers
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

struct Widget;
void sub_000000014019FF50(int nValue);   // 0x000000014019FF50
void sub_0000000140675550(Widget* pThis, Message_140CC74C0* pMessage);   // 0x0000000140675550
// iblis: differs the base handler's message, seen here with its third word as the input action's data

// The death modal: Continue, or a controller action (the first press or buttons 9, 10 and 23), calls 0x14019FF50(0);
// either way the UI is then marked pending. Other messages go to the base handler.
// 0x0000000140190BD0
void sub_0000000140190BD0(Widget* pThis, Message_140CC74C0* pMessage)
{
    if (pMessage->nTarget == call_1400649B0("ouDiedModalMessage", 0xaf64144c86024bb4ull)
        && pMessage->nAction == call_1400649B0("ontinue", 0xaf63fe4c86022652ull))
    {
        sub_000000014019FF50(0);
    }
    else if (pMessage->nTarget == call_1400649B0("nputMessage", 0xaf64044c86023084ull)
        && pMessage->nAction == call_1400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        switch (pMessage->pData->nRepeat)
        {
        case 0:
        case 9:
        case 10:
        case 23:
            sub_000000014019FF50(0);
            break;
        }
    }
    else
    {
        sub_0000000140675550(pThis, pMessage);
        return;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}
