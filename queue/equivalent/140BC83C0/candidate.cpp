struct Time_140BC83C0
{
    int nNanoseconds;   // 0x00
    int nSecond;        // 0x04
    int nMinute;        // 0x08
    int nHour;          // 0x0C
    int nDay;           // 0x10
    int nMonth;         // 0x14
    int nYear;          // 0x18
    int nWeekday;       // 0x1C
    int nYearDay;       // 0x20
    int nOffset;        // 0x24
};

// 0x0000000140BC83C0
Time_140BC83C0* sub_0000000140BC83C0(Time_140BC83C0* pTime, unsigned long long nNanoseconds, int nOffset)
{
    unsigned long long nSeconds = nNanoseconds / 1000000000;
    int nNanos = (int)(nNanoseconds - nSeconds * 1000000000);
    int nTotal = nOffset * 60 + (int)nSeconds;
    int nDays = nTotal / 86400;
    int nRem = nTotal % 86400;
    if (nRem < 0)
    {
        nRem += 86400;
        --nDays;
    }
    int nHour = nRem / 3600;
    int nMinute = nRem % 3600 / 60;
    int nSecond = nRem % 60;

    int z = nDays + 719468;
    int nEra = (z >= 0 ? z : z - 146096) / 146097;
    int nDoe = z - nEra * 146097;
    int nYoe = (nDoe - nDoe / 1460 + nDoe / 36524 - nDoe / 146096) / 365;
    int nDoy = nDoe - (365 * nYoe + nYoe / 4 - nYoe / 100);
    int nMp = (5 * nDoy + 2) / 153;
    int nDay = nDoy - (153 * nMp + 2) / 5 + 1;
    int nMonth = nMp + (nMp < 10 ? 2 : -10);
    int nYear = nYoe + nEra * 400 + (nMonth <= 1);
    int nWeekday = (nDays + 4) % 7;

    int nYearDay;
    if (nDoy >= 306)
        nYearDay = nDoy - 306;
    else if (nYear % 4 == 0 && (nYear % 100 != 0 || nYear % 400 == 0))
        nYearDay = nDoy + 60;
    else
        nYearDay = nDoy + 59;

    pTime->nNanoseconds = nNanos;
    pTime->nSecond = nSecond;
    pTime->nMinute = nMinute;
    pTime->nHour = nHour;
    pTime->nDay = nDay;
    pTime->nMonth = nMonth;
    pTime->nYear = nYear - 1900;
    pTime->nWeekday = nWeekday;
    pTime->nYearDay = nYearDay;
    pTime->nOffset = nOffset;
    return pTime;
}
