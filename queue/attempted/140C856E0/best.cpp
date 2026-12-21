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

struct Manager_C84210;
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Slot_140C87040 { char unknown[0x30]; int state; char tail[4]; };
struct Owner_140069620;
Slot_140C87040* sub_0000000140069620(Owner_140069620* self);   // 0x0000000140069620

// The fields of the slot that a timing report fills in.
struct Report_140C856E0
{
    char unk00[0x10];
    unsigned int nFlags;                    // 0x10
    char unk14[0x20 - 0x14];
    long long nElapsedMs;                   // 0x20
    void* pContext;                         // 0x28
};

struct Timer_140C856E0
{
    char unk00[0x58];
    unsigned long long nStart;              // 0x58, nanoseconds
    bool bRunning;                          // 0x60

    void Report();
};

// Takes the manager's current report slot and fills it with the milliseconds since the timer started (zero when it
// is not running) and the registry's current context.
// 0x0000000140C856E0
void Timer_140C856E0::Report()
{
    Report_140C856E0* pReport = reinterpret_cast<Report_140C856E0*>(
        sub_0000000140069620(reinterpret_cast<Owner_140069620*>(reinterpret_cast<char*>(sub_0000000140C84210()) + 0x3038)));
    long long nNow = (long long)TIME_GetNanoseconds();
    long long nElapsed = bRunning ? (nNow - (long long)nStart) / 1000000 : 0;
    void* pContext = *reinterpret_cast<void**>(reinterpret_cast<char*>(sub_0000000140C062C0()) + 0x5085F8);
    pReport->nFlags |= 6;
    pReport->nElapsedMs = nElapsed;
    pReport->pContext = pContext;
}
