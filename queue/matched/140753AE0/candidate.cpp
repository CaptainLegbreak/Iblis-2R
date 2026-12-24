extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

extern int volatile g_0000000141E09D8C;   // 0x0000000141E09D8C
extern long volatile g_0000000141D3AE10;   // 0x0000000141D3AE10
extern long volatile g_0000000141D3AE14;   // 0x0000000141D3AE14
extern long volatile g_0000000141D3A9F4;   // 0x0000000141D3A9F4

// Waits (one second at a time) until the state is 1, then sets three flags; gives up when the state is 2.
// 0x0000000140753AE0
int sub_0000000140753AE0()
{
    while ((*(volatile int*)&g_0000000141E09D8C) != 1)
    {
        if ((*(volatile int*)&g_0000000141E09D8C) == 2)
            return 0;
        Sleep(1000);
    }
    _InterlockedExchange(&g_0000000141D3AE10, 1);
    _InterlockedExchange(&g_0000000141D3AE14, 1);
    _InterlockedExchange(&g_0000000141D3A9F4, 1);
    return 0;
}
