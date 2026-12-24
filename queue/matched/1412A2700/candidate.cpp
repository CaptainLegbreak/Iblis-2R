// Source by chat 2r-l4k9 (claude-cloud-l4), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// Reads the stream's start time into the decoder state, refreshes the state's clock from it, clears the pending
// index and stamps the state with the current Unix time in seconds.
struct D2FileTimeStrc{unsigned long dwLowDateTime,dwHighDateTime;};
union ULARGE_INTEGER{struct{unsigned long LowPart,HighPart;};unsigned long long QuadPart;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141C2D868; // 0x0000000141C2D868
struct View_140CBA580;
struct Value_1412A0400;
void sub_00000001412A0400(const View_140CBA580* pText, Value_1412A0400* pValue);   // 0x00000001412A0400
inline long long Nanoseconds_1412A2700()
{
    D2FileTimeStrc ft;
    g_0000000141C2D868(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    return (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
}
inline double ReadStart_1412A2700(void* pSource)
{
    double dStart = 0.0;
    sub_00000001412A0400((const View_140CBA580*)pSource, (Value_1412A0400*)&dStart);
    return dStart;
}
struct State_1412A2700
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
struct Owner_1412A2700
{
    char aUnk00[0x8];
    State_1412A2700* pState;                // 0x08
};
struct Stats_14129AA20;
void sub_000000014129AA20(const double* pSample, Stats_14129AA20* pStats, int nMode);   // 0x000000014129AA20
// 0x00000001412A2700
void sub_00000001412A2700(Owner_1412A2700* pThis, void* pSource)
{
    pThis->pState->dStart = ReadStart_1412A2700(pSource);
    State_1412A2700* pState = pThis->pState;
    sub_000000014129AA20((const double*)&pState->dStart, (Stats_14129AA20*)pState->aClock, pState->nRate);
    pThis->pState->nPending = -1;
    long long nanos = Nanoseconds_1412A2700();
    pThis->pState->nStartSeconds = static_cast<int>(nanos / 1000000000ll);
}
