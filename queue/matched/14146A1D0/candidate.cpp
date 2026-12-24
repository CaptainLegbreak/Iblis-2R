struct D2FileTimeStrc { unsigned int dwLowDateTime; unsigned int dwHighDateTime; };
union LargeTime_14146A1D0 { struct { unsigned int dwLow; unsigned int dwHigh; }; unsigned long long qwValue; };
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
// 0x000000014146A1D0
long long* sub_000000014146A1D0(void* pClock, long long* pNow)
{
    D2FileTimeStrc tFileTime;
    g_0000000141C2D868(&tFileTime);
    LargeTime_14146A1D0 tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const unsigned long long nNanoseconds = 100 * (tTime.qwValue - 116444736000000000ull);
    *pNow = nNanoseconds;
    return pNow;
}
