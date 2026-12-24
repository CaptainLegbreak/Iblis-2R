// Resets the timer: the current time in nanoseconds goes into its start, last and both mark fields.
union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

// Inlined across files (LTCG).
struct TimePoint_0000000140C096C0 { unsigned long long nValue; };
inline TimePoint_0000000140C096C0 TIME_Now()
{
    _LARGE_INTEGER tCounter;
    QueryPerformanceCounter(&tCounter);
    const unsigned long long nCounter = tCounter.QuadPart;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const unsigned long long nWhole = nCounter / nFrequency;
    const unsigned long long nPart = nCounter % nFrequency;
    TimePoint_0000000140C096C0 tNow = { nWhole * 1000000000 + nPart * 1000000000 / nFrequency };
    return tNow;
}

struct Timer_0000000140C096C0
{
    void* pUnk00;                           // 0x00
    TimePoint_0000000140C096C0 tStart;              // 0x08
    char aUnk10[0x10];
    TimePoint_0000000140C096C0 tLast;               // 0x20
    TimePoint_0000000140C096C0 tMark1;              // 0x28
    TimePoint_0000000140C096C0 tMark2;              // 0x30
};

// 0x0000000140C096C0
void sub_0000000140C096C0(Timer_0000000140C096C0* pThis)
{
    pThis->tStart = TIME_Now();
    pThis->tLast = pThis->tStart;
    pThis->tMark1 = pThis->tStart;
    pThis->tMark2 = pThis->tStart;
}
