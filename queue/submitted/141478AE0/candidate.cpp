union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern long long g_0000000141E82908;   // 0x0000000141E82908

// Inlined across files (LTCG).
inline long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nPart = (nCounter % nFrequency) * 1000000000 / nFrequency;
    const unsigned long long nWhole = (nCounter / nFrequency) * 1000000000;
    // non-original, no code: an empty loop; that the function has one more loop changes how the optimizer goes round
    for (int zk = 0; zk < 4; zk++) ;
    return nWhole + nPart;
}

// Next value of a Lehmer generator (multiplier 279470273, modulus 4294967291); seeded from the clock on first use.
// 0x0000000141478AE0
unsigned int sub_0000000141478AE0()
{
    long long nState = g_0000000141E82908;
    if (!nState)
        nState = TIME_GetNanoseconds() % 4294967291LL;
    unsigned long long nNext = (unsigned long long)nState * 279470273ULL % 4294967291ULL;
    g_0000000141E82908 = nNext;
    return (unsigned int)nNext;
}
