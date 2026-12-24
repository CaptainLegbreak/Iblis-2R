#include <intrin.h>

union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(_LARGE_INTEGER* lpFrequency);

// The measured overhead of reading the time-stamp counter: without and with a serialising cpuid.
extern unsigned int g_0000000141CFAEF0[2];   // 0x0000000141CFAEF0

// Measures how many ticks a time-stamp counter read costs (the smallest of 256 tries, capped at 150 without and
// 500 with cpuid). Fails when there is no performance counter.
// 0x000000014077AF80
bool sub_000000014077AF80()
{
    _LARGE_INTEGER tFrequency;
    if (!QueryPerformanceFrequency(&tFrequency))
        return false;
    unsigned long long nSmallest = 0;
    for (unsigned int nMode = 0; nMode < 2; ++nMode)
    {
        unsigned long long nTicks;
        for (int nTry = 0x100; nTry; --nTry)
        {
            int aFirst[4];
            if (nMode)
                __cpuid(aFirst, 0);
            volatile unsigned long long nStart = __rdtsc();
            int aSecond[4];
            if (nMode)
                __cpuid(aSecond, 0);
            volatile unsigned long long nStop = __rdtsc();
            nTicks = nStop - nStart;
            if (nTicks >= nSmallest)
                nTicks = nSmallest;
            nSmallest = nTicks;
        }
        const unsigned long long nCap = nMode ? 500 : 150;
        g_0000000141CFAEF0[nMode] = static_cast<unsigned int>(nTicks < nCap ? nTicks : nCap);
    }
    return true;
}
