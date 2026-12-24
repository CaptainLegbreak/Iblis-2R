// 0x00000001406AA320  run an initializer once: a once flag (0 idle, 1 running, 2 done) guards a
// callable that wraps sub_00000001406A9FE0; a thread that finds it running sleeps until it finishes.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long long _InterlockedCompareExchange64(long long volatile* pDest, long long nExchange, long long nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)

struct sub_00000001406AA320_Callable;
typedef void (*sub_00000001406AA320_InvokeFn)(sub_00000001406AA320_Callable* pThis);
struct sub_00000001406A25B0_CallableVtbl
{
    void* pfnSlot0;
    sub_00000001406AA320_InvokeFn pfnInvoke;   // 0x08
};
struct sub_00000001406AA320_Callable
{
    const sub_00000001406A25B0_CallableVtbl* pVtbl;   // 0x00
    void (*pfnTarget)();                              // 0x08
    bool bDone;                                       // 0x10
};

void sub_00000001406A9FE0();   // 0x00000001406A9FE0
extern const sub_00000001406A25B0_CallableVtbl g_000000014167D870;   // 0x000000014167D870
extern volatile long long g_0000000141E08F70;   // 0x0000000141E08F70

// 0x00000001406AA320
void sub_00000001406AA320(void* p1, void* p2)   // callers pass two arguments that it does not use
{
    if (g_0000000141E08F70 == 2)
        return;
    sub_00000001406AA320_Callable tCallable;
    tCallable.pVtbl = &g_000000014167D870;
    tCallable.pfnTarget = sub_00000001406A9FE0;
    tCallable.bDone = false;
    if (g_0000000141E08F70 == 2)
        return;
    long long nPrevious = _InterlockedCompareExchange64(&g_0000000141E08F70, 1, 0);
    if (nPrevious == 0)
    {
        tCallable.pVtbl->pfnInvoke(&tCallable);
        g_0000000141E08F70 = 2;
        return;
    }
    if (nPrevious != 1)
        return;
    do
    {
        Sleep(0);
    } while (g_0000000141E08F70 == 1);
}
