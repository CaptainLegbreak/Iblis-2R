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

struct Session_1404A2980
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnTimeout();

    char a08[0x0C];
    int nState;                             // 0x14
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
    unsigned long long nLastSent;           // 0x28
    unsigned long long nLastReceived;       // 0x30
    char a38[0x2F0 - 0x38];
    bool bClosing;                          // 0x2F0

    bool IsAlive();
};

// Checks that the connected session has heard from its peer within 15 seconds; otherwise times it out.
// 0x00000001404A2980
bool Session_1404A2980::IsAlive()
{
    if (nState == 1 || (nState == 3 ? pFirst != 0 : nState == 2 && pSecond != 0))
    {
        if (!bClosing && nLastSent)
        {
            unsigned long long nNow = TIME_GetNanoseconds();
            if (nNow - nLastSent <= 15000000000ull && (!nLastReceived || nNow - nLastReceived <= 15000000000ull))
                return true;
            OnTimeout();
        }
    }
    return false;
}
