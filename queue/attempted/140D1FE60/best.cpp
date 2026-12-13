union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
extern int g_0000000141EBE5EC;   // 0x0000000141EBE5EC
void* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140D20080(void* pThis, unsigned long long nNow);   // 0x0000000140D20080

// Inlined across files (LTCG).
inline unsigned long long TIME_GetNanoseconds()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141D1CA38();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// When the feature is enabled, updates the object with the current time in nanoseconds.
// 0x0000000140D1FE60
void sub_0000000140D1FE60(void* pThis)
{
    if (!sub_0000000140073B10(g_0000000141EBE5EC))
        return;
    sub_0000000140D20080(pThis, TIME_GetNanoseconds());
}
