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

struct Session_140C09890
{
    char pad0[0x5081C8];
    unsigned int nId;                       // 0x5081C8
};

struct Registry_140B8B7B0
{
    char pad0[0x508578];
    int nState;                             // 0x508578
    int n50857C;                            // 0x50857C
    long long nStartTime;                   // 0x508580
    long long nEndTime;                     // 0x508588
    Session_140C09890* pSession;            // 0x508590
    int n508598;                            // 0x508598
    int nSessionState;                      // 0x50859C
};

// A telemetry message: three optional integer fields with their has-bits.
struct TimingMessage_140C09890
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    long long nElapsedMs;                   // 0x18  bit 0
    long long nSinceLastMs;                 // 0x20  bit 1
    unsigned long long nSessionId;          // 0x28  bit 2
};

struct Tracker_140C09890
{
    char pad0[0x38];
    unsigned long long nLastTime;           // 0x38
    bool bHaveLast;                         // 0x40
};

Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
char* sub_0000000140C088E0();   // 0x0000000140C088E0
void* sub_00000001400642E0(void* pEntry);   // 0x00000001400642E0

// Records the time since the session started (or its whole length once it ended), the session id while one is
// active, and the time since the previous record, all in milliseconds.
// 0x0000000140C09890
void sub_0000000140C09890(Tracker_140C09890* pTracker, void* pUnused2, void* pUnused3, void* pUnused4)
{
    struct W_nNow_4 { unsigned long long v; }; W_nNow_4 w_nNow; w_nNow.v = TIME_GetNanoseconds();
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    long long nElapsed;
    if (pRegistry->nState == 2)
        nElapsed = TIME_GetNanoseconds() - pRegistry->nStartTime;
    else
        nElapsed = pRegistry->nEndTime - pRegistry->nStartTime;
    long long nElapsedMs = nElapsed / 1000000;
    TimingMessage_140C09890* pMessage = (TimingMessage_140C09890*)sub_00000001400642E0(sub_0000000140C088E0() + 0x2848);
    Registry_140B8B7B0* pCurrent = sub_0000000140B8B7B0();
    unsigned long long nSessionId = 0;
    if (pCurrent->nState == 6 && pCurrent->pSession && pCurrent->nSessionState != 11)
        nSessionId = pCurrent->pSession->nId;
    pMessage->nHasBits |= 4;
    pMessage->nSessionId = nSessionId;
    pMessage->nHasBits |= 1;
    pMessage->nElapsedMs = nElapsedMs;
    if (pTracker->bHaveLast)
    {
        pMessage->nHasBits |= 2;
        pMessage->nSinceLastMs = (long long)(w_nNow.v - pTracker->nLastTime) / 1000000;
    }
    pTracker->nLastTime = w_nNow.v;
    if (!pTracker->bHaveLast)
        pTracker->bHaveLast = true;
}
