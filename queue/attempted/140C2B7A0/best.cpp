extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);

struct Timer_140C2B7A0
{
    void* pImpl;                        // 0x00
    char aUnk08[0x08];
    bool bActive;                       // 0x10
};

extern bool g_0000000141956141;   // 0x0000000141956141
extern long long g_0000000141956148;   // 0x0000000141956148
extern Timer_140C2B7A0* g_00000001419561A0;   // 0x00000001419561A0
typedef unsigned long long (*Frequency_140C2B7A0)();
extern Frequency_140C2B7A0 sub_0000000141C2D860;   // 0x0000000141C2D860

bool sub_00000001405DE220(Timer_140C2B7A0* pTimer);   // 0x00000001405DE220
int sub_00000001405DE4D0(Timer_140C2B7A0* pTimer);   // 0x00000001405DE4D0

// Milliseconds since the start time: from the active timer when it can answer, otherwise from the performance counter.
// 0x0000000140C2B7A0
int sub_0000000140C2B7A0(long long nUnused)
{
    if (!g_0000000141956141)
        return 0;
    int nResult;
    Timer_140C2B7A0* pTimer = g_00000001419561A0;
    if (pTimer->bActive && pTimer->pImpl && sub_00000001405DE220(pTimer))
    {
        nResult = sub_00000001405DE4D0(g_00000001419561A0);
    }
    else
    {
        QueryPerformanceCounter(&nUnused);
        unsigned long long nCount = (unsigned long long)nUnused;
        unsigned long long nFrequency = sub_0000000141C2D860();
        long long nNanoseconds = (long long)((nCount / nFrequency) * 1000000000 + (nCount % nFrequency) * 1000000000 / nFrequency);
        nResult = (int)((nNanoseconds - g_0000000141956148) / 1000000);
    }
    return nResult;
}
