extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);

struct Timer_140CA72B0
{
    void* pImpl;                        // 0x00
    char aUnk08[0x08];
    bool bActive;                       // 0x10
};

extern bool g_0000000141A45331;   // 0x0000000141A45331
extern long long g_0000000141A45338;   // 0x0000000141A45338
extern Timer_140CA72B0* g_0000000141A45390;   // 0x0000000141A45390
typedef unsigned long long (*Frequency_140CA72B0)();
extern Frequency_140CA72B0 sub_0000000141D1CA38;   // 0x0000000141D1CA38

bool sub_000000014064DB40(Timer_140CA72B0* pTimer);   // 0x000000014064DB40
int sub_000000014064DDF0(Timer_140CA72B0* pTimer);   // 0x000000014064DDF0

// Milliseconds since the start time: from the active timer when it can answer, otherwise from the performance counter.
// 0x0000000140CA72B0
int sub_0000000140CA72B0(long long nUnused)
{
    if (!g_0000000141A45331)
        return 0;
    int nResult;
    Timer_140CA72B0* pTimer = g_0000000141A45390;
    if (pTimer->bActive && pTimer->pImpl && sub_000000014064DB40(pTimer))
    {
        nResult = sub_000000014064DDF0(g_0000000141A45390);
    }
    else
    {
        QueryPerformanceCounter(&nUnused);
        unsigned long long nCount = (unsigned long long)nUnused;
        unsigned long long nFrequency = sub_0000000141D1CA38();
        long long nNanoseconds = (long long)((nCount / nFrequency) * 1000000000 + (nCount % nFrequency) * 1000000000 / nFrequency);
        nResult = (int)((nNanoseconds - g_0000000141A45338) / 1000000);
    }
    return nResult;
}
