// 0x0000000140729870  run an initializer once: a once flag (0 idle, 1 running, 2 done) guards a
// callable that wraps sub_0000000140729530; a thread that finds it running sleeps until it finishes.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long long _InterlockedCompareExchange64(long long volatile* pDest, long long nExchange, long long nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)

struct sub_0000000140729870_Callable;
typedef void (*sub_0000000140729870_InvokeFn)(sub_0000000140729870_Callable* pThis);
struct sub_0000000140729870_CallableVtbl
{
    void* pfnSlot0;
    sub_0000000140729870_InvokeFn pfnInvoke;   // 0x08
};
struct sub_0000000140729870_Callable
{
    const sub_0000000140729870_CallableVtbl* pVtbl;   // 0x00
    void (*pfnTarget)();                              // 0x08
    bool bDone;                                       // 0x10
};

void sub_0000000140729530();   // 0x0000000140729530
extern const sub_0000000140729870_CallableVtbl g_000000014176AF18;   // 0x000000014176AF18
extern volatile long long g_0000000141EF82E0;   // 0x0000000141EF82E0

// 0x0000000140729870
void sub_0000000140729870(void* p1, void* p2)   // callers pass two arguments that it does not use
{
    if (g_0000000141EF82E0 == 2)
        return;
    sub_0000000140729870_Callable tCallable;
    tCallable.pVtbl = &g_000000014176AF18;
    tCallable.pfnTarget = sub_0000000140729530;
    tCallable.bDone = false;
    if (g_0000000141EF82E0 == 2)
        return;
    long long nPrevious = _InterlockedCompareExchange64(&g_0000000141EF82E0, 1, 0);
    if (nPrevious == 0)
    {
        tCallable.pVtbl->pfnInvoke(&tCallable);
        g_0000000141EF82E0 = 2;
        return;
    }
    if (nPrevious != 1)
        return;
    do
    {
        Sleep(0);
    } while (g_0000000141EF82E0 == 1);
}
