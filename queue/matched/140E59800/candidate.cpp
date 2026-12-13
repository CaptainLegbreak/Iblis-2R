extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern volatile long g_0000000141F64F24;   // 0x0000000141F64F24
void sub_0000000140E59400();   // 0x0000000140E59400

// One-time initialization: the first caller runs it and marks it done (state 2); the others wait until it is.
// 0x0000000140E59800
void sub_0000000140E59800()
{
    if (_InterlockedCompareExchange(&g_0000000141F64F24, 1, 0) == 0)
    {
        sub_0000000140E59400();
        _InterlockedIncrement(&g_0000000141F64F24);
        return;
    }
    while (_InterlockedCompareExchange(&g_0000000141F64F24, 2, 2) != 2)
        Sleep(0);
}
