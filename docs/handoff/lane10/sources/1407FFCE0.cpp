union LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);

struct Timer_1407FFCE0
{
    double dSecondsPerTick;                 // 0x00
    long long nStart;                       // 0x08
    long long nElapsed;                     // 0x10
};

// Timer constructor: seconds per performance-counter tick (one microsecond when no counter), with both counts cleared.
// 0x00000001407FFCE0
Timer_1407FFCE0* sub_00000001407FFCE0(Timer_1407FFCE0* pTimer)
{
    LARGE_INTEGER tFrequency;
    QueryPerformanceFrequency(&tFrequency);
    if (tFrequency.QuadPart)
        pTimer->dSecondsPerTick = 1.0 / (double)(unsigned long long)tFrequency.QuadPart;
    else
        pTimer->dSecondsPerTick = 1e-06;
    pTimer->nStart = 0;
    pTimer->nElapsed = 0;
    return pTimer;
}
