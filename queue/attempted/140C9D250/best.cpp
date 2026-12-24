union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
extern int g_0000000141DD2314;   // 0x0000000141DD2314
void* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140C9D470(void* pThis, unsigned long long nNow);   // 0x0000000140C9D470

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// When the feature is enabled, updates the object with the current time in nanoseconds.
// 0x0000000140C9D250
void sub_0000000140C9D250(void* pThis)
{
    if (!sub_000000014006B290(g_0000000141DD2314))
        return;
    sub_0000000140C9D470(pThis, TIME_GetNanoseconds());
}
