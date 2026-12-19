// 0x0000000140713320  the empty string, created once: a once flag (0 idle, 1 running, 2 done) guards a
// callable that wraps sub_0000000140A69260; a thread that finds it running sleeps until it finishes.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long long _InterlockedCompareExchange64(long long volatile* pDest, long long nExchange, long long nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)

struct sub_00000001407122B0_Callable;
typedef void (*sub_00000001407122B0_InvokeFn)(sub_00000001407122B0_Callable* pThis);
struct sub_00000001407122B0_CallableVtbl
{
    void* pfnSlot0;
    sub_00000001407122B0_InvokeFn pfnInvoke;   // 0x08
};
struct sub_00000001407122B0_Callable
{
    const sub_00000001407122B0_CallableVtbl* pVtbl;   // 0x00
    void (*pfnTarget)();                              // 0x08
    bool bDone;                                       // 0x10
};

void sub_0000000140A69260();   // 0x0000000140A69260
extern const sub_00000001407122B0_CallableVtbl g_000000014176AF18;   // 0x000000014176AF18
extern volatile long long g_0000000141DEAF50;   // 0x0000000141DEAF50
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

// 0x0000000140713320
ProtoString_1413B9650* sub_0000000140713320()
{
    if (g_0000000141DEAF50 != 2)
    {
        sub_00000001407122B0_Callable tCallable;
        tCallable.pVtbl = &g_000000014176AF18;
        tCallable.pfnTarget = sub_0000000140A69260;
        tCallable.bDone = false;
        if (g_0000000141DEAF50 != 2)
        {
            long long nPrevious = _InterlockedCompareExchange64(&g_0000000141DEAF50, 1, 0);
            if (nPrevious == 0)
            {
                tCallable.pVtbl->pfnInvoke(&tCallable);
                g_0000000141DEAF50 = 2;
            }
            else if (nPrevious == 1)
            {
                do
                {
                    Sleep(0);
                } while (g_0000000141DEAF50 == 1);
            }
        }
    }
    return g_0000000141DEAF58;
}
