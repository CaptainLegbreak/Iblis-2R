extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
extern "C" long _InterlockedCompareExchange(long volatile* pDestination, long nExchange, long nComparand);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedIncrement)

void sub_0000000140E459F0();   // 0x0000000140E459F0
extern volatile long g_0000000141F64F18;   // 0x0000000141F64F18

// Runs the one-time setup on the first call; later callers wait until it has finished.
// 0x0000000140E4DC80
void sub_0000000140E4DC80()
{
    if (_InterlockedCompareExchange(&g_0000000141F64F18, 1, 0) == 0)
    {
        sub_0000000140E459F0();
        _InterlockedIncrement(&g_0000000141F64F18);
        return;
    }
    while (_InterlockedCompareExchange(&g_0000000141F64F18, 2, 2) != 2)
        Sleep(0);
}
