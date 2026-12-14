extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)
extern "C" unsigned __int64 __rdtsc();
#pragma intrinsic(__rdtsc)
extern "C" __declspec(dllimport) unsigned long GetCurrentProcessId();
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

extern long volatile g_0000000141EBB548;   // 0x0000000141EBB548

union Ticks_140F6BFE0
{
    unsigned __int64 nValue;
    struct
    {
        unsigned int nLow;
        unsigned int nHigh;
    };
};

// Mixes a call counter, the time-stamp counter, the process id and the thread id into a seed.
// 0x0000000140F6BFE0
unsigned int sub_0000000140F6BFE0()
{
    unsigned int nCount = _InterlockedIncrement(&g_0000000141EBB548);
    Ticks_140F6BFE0 tTicks;
    tTicks.nValue = __rdtsc();
    unsigned int nProcess = GetCurrentProcessId();
    unsigned int nThread = GetCurrentThreadId();
    return nThread * 0xEB15D + tTicks.nLow * 0xFD6D + tTicks.nHigh * 0xEE7B + nCount * 0x3495D + nProcess * 0xBFDD;
}
