struct DateTime_140BC86A0
{
    int nNanosecond;                        // 0x00
    int nSecond;                            // 0x04
    int nMinute;                            // 0x08
    int nHour;                              // 0x0C
    int nDay;                               // 0x10
    int nMonth;                             // 0x14 (0 = January)
    int nYear;                              // 0x18 (since 1900)
    int n1C;
    int n20;
    int nUtcOffset;                         // 0x24 (minutes)
};

// Days before a date in its year; the March-based month formula, then January and February's days.
static __forceinline int DayOfYear(int nYear, int nMonth, int nDay)
{
    int nMonthIndex = nMonth;
    int nDays = ((nMonthIndex >= 2 ? -2 : 10) + nMonthIndex) * 153;
    nDays = (nDays + 2) / 5 + nDay;
    const int& nDaysRef = nDays;
    if (nDaysRef > 306)
        return nDaysRef - 307;
    return nDaysRef + ((nYear % 4 == 0 && (nYear % 100 != 0 || nYear % 400 == 0)) ? 59 : 58);
}

// Nanoseconds since 1970 for a broken-down time.
// 0x0000000140BC86A0
long long sub_0000000140BC86A0(const DateTime_140BC86A0* pTime)
{
    int nYear = pTime->nYear;
    long long nDays = (long long)DayOfYear(nYear + 1900, pTime->nMonth, pTime->nDay) - (nYear - 1) / 100 + (nYear + 299) / 400
        + (long long)(nYear - 70) * 365 + (nYear - 69) / 4;
    long long nHours = nDays * 24 + pTime->nHour;
    long long nMinutes = nHours * 60 + (pTime->nMinute - pTime->nUtcOffset);
    long long nSeconds = nMinutes * 60 + pTime->nSecond;
    return nSeconds * 1000000000 + pTime->nNanosecond;
}
