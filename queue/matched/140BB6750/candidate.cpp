union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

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

struct Timer_140BB6750
{
    char pad000[0x188];
    int nId;                       // 0x1B8
    int nKind;                     // 0x1BC
    bool bRunning;                 // 0x1C0
    char pad1C1[0x0F];
    unsigned long long nStartNs;   // 0x1D0
};

// Starts the timer: records its id and kind and the current time in nanoseconds.
// 0x0000000140BB6750
void sub_0000000140BB6750(Timer_140BB6750* pTimer, int nId, int nKind)
{
    pTimer->nId = nId;
    pTimer->nKind = nKind;
    unsigned long long nNow = TIME_GetNanoseconds();
    pTimer->bRunning = true;
    pTimer->nStartNs = nNow;
}
