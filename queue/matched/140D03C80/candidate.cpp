struct D2FileTimeStrc{unsigned long dwLowDateTime,dwHighDateTime;};
union ULARGE_INTEGER{struct{unsigned long LowPart,HighPart;};unsigned long long QuadPart;};
typedef void(*D2GetSystemTimeFn)(D2FileTimeStrc*);
extern D2GetSystemTimeFn g_0000000141D1CA40; // 0x0000000141D1CA40

// Time left until a moment, split into days, hours, minutes and seconds.
struct TimeLeft_140D03C80
{
    int nSeconds;                           // 0x00
    int nMinutes;                           // 0x04
    int nHours;                             // 0x08
    int nDays;                              // 0x0C
};

// Splits the time from now (system clock, Unix seconds) until nTarget into days, hours, minutes and seconds.
// 0x0000000140D03C80
TimeLeft_140D03C80 sub_0000000140D03C80(unsigned long long nTarget)
{
    D2FileTimeStrc ft;
    g_0000000141D1CA40(&ft);
    ULARGE_INTEGER stamp;
    stamp.HighPart = ft.dwHighDateTime;
    stamp.LowPart = ft.dwLowDateTime;
    long long nanos = (long long)(stamp.QuadPart * 100ull + 0x5e6684f4b3960000ull);
    unsigned long long nLeft = nTarget - (unsigned long long)(nanos / 1000000000ll);

    int nDaySeconds = 86400, nHourSeconds = 3600;   // plain locals: folded into the subtractions later than a literal
    int nDays = 0;
    if (nLeft > nDaySeconds)
        nDays = (int)(nLeft / nDaySeconds);
    nLeft -= (long long)nDays * nDaySeconds;
    int nHours = 0;
    if (nLeft > nHourSeconds)
        nHours = (int)(nLeft / nHourSeconds);
    nLeft -= (long long)nHours * nHourSeconds;
    int nMinutes = 0;
    if (nLeft > 60)
        nMinutes = (int)(nLeft / 60);

    TimeLeft_140D03C80 tResult;
    tResult.nMinutes = nMinutes;
    tResult.nHours = nHours;
    tResult.nDays = nDays;
    tResult.nSeconds = (int)nLeft - nMinutes * 60;
    return tResult;
}
