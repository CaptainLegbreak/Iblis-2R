extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern volatile long g_0000000141E75CB4;   // 0x0000000141E75CB4
void sub_0000000140DD5130();   // 0x0000000140DD5130

// One-time initialization: the first caller runs it and marks it done (state 2); the others wait until it is.
// 0x0000000140DD5530
void sub_0000000140DD5530()
{
    if (_InterlockedCompareExchange(&g_0000000141E75CB4, 1, 0) == 0)
    {
        sub_0000000140DD5130();
        _InterlockedIncrement(&g_0000000141E75CB4);
        return;
    }
    while (_InterlockedCompareExchange(&g_0000000141E75CB4, 2, 2) != 2)
        Sleep(0);
}
