extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int volatile g_0000000141EF8FFC;   // 0x0000000141EF8FFC
extern long volatile g_0000000141E2A0C0;   // 0x0000000141E2A0C0
extern long volatile g_0000000141E2A0C4;   // 0x0000000141E2A0C4
extern long volatile g_0000000141E29C74;   // 0x0000000141E29C74

// Waits (one second at a time) until the state is 1, then sets three flags; gives up when the state is 2.
// 0x00000001407C46B0
int sub_00000001407C46B0()
{
    while ((*(volatile int*)&g_0000000141EF8FFC) != 1)
    {
        if ((*(volatile int*)&g_0000000141EF8FFC) == 2)
            return 0;
        Sleep(1000);
    }
    _InterlockedExchange(&g_0000000141E2A0C0, 1);
    _InterlockedExchange(&g_0000000141E2A0C4, 1);
    _InterlockedExchange(&g_0000000141E29C74, 1);
    return 0;
}
