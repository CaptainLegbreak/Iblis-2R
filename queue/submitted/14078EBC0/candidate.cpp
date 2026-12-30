union LARGE_INTEGER
{
    long long QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);

// Seconds per performance-counter tick; one microsecond when there is no counter.
inline double SecondsPerTick_14078EBC0()
{
    unsigned long long nFrequency;
    QueryPerformanceFrequency((LARGE_INTEGER*)&nFrequency);
    return nFrequency ? 1.0 / (double)nFrequency : 1e-06;
}

struct Timer_14078EBC0
{
    double dSecondsPerTick;                 // 0x00
    long long nStart;                       // 0x08
    long long nElapsed;                     // 0x10
};

// Timer constructor: seconds per performance-counter tick (one microsecond when no counter), with both counts cleared.
// 0x000000014078EBC0
Timer_14078EBC0* sub_000000014078EBC0(Timer_14078EBC0* pTimer)
{
    pTimer->dSecondsPerTick = SecondsPerTick_14078EBC0();
    pTimer->nStart = 0;
    pTimer->nElapsed = 0;
    return pTimer;
}
