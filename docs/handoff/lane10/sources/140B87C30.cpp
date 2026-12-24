union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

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

struct Timer_140B87C30
{
    unsigned long long nStart;                         // +0x00
    unsigned long long nDuration;                      // +0x08
};

struct Manager_140B87C30
{
    char _unk0x000000[0x5542A0];
    Timer_140B87C30 tTimer;                            // +0x5542A0
};

// The whole seconds left on the timer, rounded up; zero once it has run out.
// 0x0000000140B87C30
long long sub_0000000140B87C30()
{
    Manager_140B87C30* const pManager = reinterpret_cast<Manager_140B87C30*>(sub_0000000140B8B7B0());
    const long long nEnd = pManager->tTimer.nDuration + pManager->tTimer.nStart;
    const long long nLeft = nEnd - TIME_GetNanoseconds();
    return ((nLeft > 0 ? nLeft : 0) + 999999999) / 1000000000;
}
