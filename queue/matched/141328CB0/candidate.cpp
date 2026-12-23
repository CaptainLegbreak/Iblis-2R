// Source by chat 2r-l4k9 (claude-cloud-l4), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Reads the stream's start time into the decoder state, refreshes the state's clock from it, clears the pending
// index and stamps the state with the current Unix time in seconds.
struct D2FileTimeStrc{unsigned long dwLowDateTime,dwHighDateTime;};
union ULARGE_INTEGER{struct{unsigned long LowPart,HighPart;};unsigned long long QuadPart;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40
struct Text_141326770;
struct Value_1413269B0;
void sub_00000001413269B0(const Text_141326770* pText, Value_1413269B0* pValue);   // 0x00000001413269B0
inline long long Nanoseconds_141328CB0()
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    return (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
}
inline double ReadStart_141328CB0(void* pSource)
{
    double dStart = 0.0;
    sub_00000001413269B0((const Text_141326770*)pSource, (Value_1413269B0*)&dStart);
    return dStart;
}
struct State_141328CB0
{
    char aUnk000[0xAC];
    int nStartSeconds;                      // 0xAC
    int nPending;                           // 0xB0
    char aUnkB4[0x4];
    char aClock[0x68];                      // 0xB8
    int nRate;                              // 0x120
    char aUnk124[0x5C];
    double dStart;                          // 0x180
};
struct Owner_141328CB0
{
    char aUnk00[0x8];
    State_141328CB0* pState;                // 0x08
};
struct Stats_141320FD0;
void sub_0000000141320FD0(const double* pSample, Stats_141320FD0* pStats, int nMode);   // 0x0000000141320FD0
// 0x0000000141328CB0
void sub_0000000141328CB0(Owner_141328CB0* pThis, void* pSource)
{
    pThis->pState->dStart = ReadStart_141328CB0(pSource);
    State_141328CB0* pState = pThis->pState;
    sub_0000000141320FD0((const double*)&pState->dStart, (Stats_141320FD0*)pState->aClock, pState->nRate);
    pThis->pState->nPending = -1;
    long long nanos = Nanoseconds_141328CB0();
    pThis->pState->nStartSeconds = static_cast<int>(nanos / 1000000000ll);
}
