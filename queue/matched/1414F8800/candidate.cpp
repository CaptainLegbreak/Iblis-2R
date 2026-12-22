struct D2FileTimeStrc { unsigned int dwLowDateTime; unsigned int dwHighDateTime; };
union LargeTime_1414F8800 { struct { unsigned int dwLow; unsigned int dwHigh; }; unsigned long long qwValue; };
typedef void (*GetSystemTimeFn_1414F8800)(D2FileTimeStrc* pFileTime);
extern GetSystemTimeFn_1414F8800 g_0000000141D1CA40;   // 0x0000000141D1CA40
// 0x00000001414F8800
long long* sub_00000001414F8800(void* pClock, long long* pNow)
{
    D2FileTimeStrc tFileTime;
    g_0000000141D1CA40(&tFileTime);
    LargeTime_1414F8800 tTime;
    tTime.dwHigh = tFileTime.dwHighDateTime;
    tTime.dwLow = tFileTime.dwLowDateTime;
    const unsigned long long nNanoseconds = 100 * (tTime.qwValue - 116444736000000000ull);
    *pNow = nNanoseconds;
    return pNow;
}
