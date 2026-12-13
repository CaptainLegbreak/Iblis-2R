extern "C" void _mm_mfence(void);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct sub_0000000140F14C40_Guard
{
    long volatile* pLock;
};

struct sub_0000000140F14C40_Call
{
    void (*pfnCallback)();
    void (*pfnInvoke)(void (*pfnCallback)());
};

extern char g_0000000141EBB160[];   // 0x0000000141EBB160
extern char g_0000000141EBB150[];   // 0x0000000141EBB150

void sub_000000014093E9A0(sub_0000000140F14C40_Guard* pGuard, void* pMutex);   // 0x000000014093E9A0
void sub_0000000140F0F2C0(void* pOnce, unsigned char* pResult, sub_0000000140F14C40_Call* pCall);   // 0x0000000140F0F2C0
void sub_0000000140F14BF0();   // 0x0000000140F14BF0
void sub_0000000140F14CC0(void (*pfnCallback)());   // 0x0000000140F14CC0

// 0x0000000140F14C40
bool sub_0000000140F14C40()
{
    sub_0000000140F14C40_Call call;
    call.pfnInvoke = sub_0000000140F14CC0;
    call.pfnCallback = sub_0000000140F14BF0;
    sub_0000000140F14C40_Guard guard;
    sub_000000014093E9A0(&guard, g_0000000141EBB160);
    unsigned char nResult;
    sub_0000000140F0F2C0(g_0000000141EBB150, &nResult, &call);
    _mm_mfence();
    _InterlockedExchange(guard.pLock, 0);
    return true;
}
