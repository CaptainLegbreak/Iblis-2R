#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Spin lock acquire: takes the lock (0 to 1), or sleeps 1 ms while it is held (1) and retries; returns false when the
// lock is closed (2).
struct InitOnce_0000000140A55E30;

// 0x0000000140A68AA0
bool sub_0000000140A68AA0(InitOnce_0000000140A55E30* pOnce)
{
    long volatile* pLock = (long volatile*)pOnce;
    long nState = _InterlockedCompareExchange(pLock, 1, 0);
    while (nState != 0)
    {
        if (nState == 2)
            return false;
        do
        {
            Sleep(1);
        } while (_InterlockedCompareExchange(pLock, 0, 0) == 1);
        nState = _InterlockedCompareExchange(pLock, 1, 0);
    }
    return true;
}
