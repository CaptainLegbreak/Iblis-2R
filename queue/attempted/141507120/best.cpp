extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern long long g_0000000141F71B48;   // 0x0000000141F71B48

// Inlined across files (LTCG).
inline long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    return (nCounter / nFrequency) * 1000000000 + (nCounter % nFrequency) * 1000000000 / nFrequency;
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nCounter) { _ReadWriteBarrier(); }

}

// Next value of a Lehmer generator (multiplier 279470273, modulus 4294967291); seeded from the clock on first use.
// 0x0000000141507120
unsigned int sub_0000000141507120()
{
    long long nState = g_0000000141F71B48;
    if (!nState)
        nState = TIME_GetNanoseconds() % 4294967291LL;
    unsigned long long nNext = (unsigned long long)nState * 279470273ULL % 4294967291ULL;
    g_0000000141F71B48 = nNext;
    return (unsigned int)nNext;
}
