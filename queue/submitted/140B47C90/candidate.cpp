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

template <class T> inline const T& Min_140B47C90(const T& a, const T& b) { return b < a ? b : a; }

struct Backoff_140B47C90
{
    unsigned char pad00[0x30];
    unsigned long long nLastTime;   // 0x30
    long long nDelay;               // 0x38
    unsigned int nAttempts;         // 0x40
};

// Doubles a 5 s base delay once per earlier attempt (capped at 120 s), scales it, and records the attempt time.
// 0x0000000140B47C90
void sub_0000000140B47C90(Backoff_140B47C90* pThis, double dScale)
{
    struct W_nDelay_4 { long long v; }; W_nDelay_4 w_nDelay; w_nDelay.v = 5000000000ll;
    long long nMax = 120000000000ll;
    unsigned int i = 0;
    while (i < pThis->nAttempts)
    {
        w_nDelay.v *= 2;
        if (w_nDelay.v > nMax)
            break;
        ++i;
    }
    pThis->nLastTime = TIME_GetNanoseconds();
    if (w_nDelay.v < nMax)
        nMax = w_nDelay.v;
    ++pThis->nAttempts;
    pThis->nDelay = (long long)((double)nMax * dScale);
}
