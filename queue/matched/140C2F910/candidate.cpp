union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38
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

struct Event_140C2F910
{
    int nState;                             // 0x00
    bool bFlag;                             // 0x04
    unsigned char pad05[0x10 - 0x05];
    unsigned long long nTime;               // 0x10
};

// Stamps the event with the current time and, for a nonzero source state, sets its state to 6 (source state 1) or 7.
// 0x0000000140C2F910
void sub_0000000140C2F910(Event_140C2F910* pEvent, const int* pSourceState)
{
    pEvent->nTime = TIME_GetNanoseconds();
    if (*pSourceState != 0)
    {
        pEvent->bFlag = false;
        pEvent->nState = *pSourceState == 1 ? 6 : 7;
    }
}
