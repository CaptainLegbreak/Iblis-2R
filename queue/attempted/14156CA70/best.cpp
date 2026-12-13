struct StreamIter_14156CA70
{
    void* pStreambuf;
    unsigned long long nState;
};

struct tm_14156CA70
{
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
};

int sub_0000000141548C4C(StreamIter_14156CA70& first, StreamIter_14156CA70& last, unsigned long long nOffset, const char* pNames);   // 0x0000000141548C4C

struct TimeGet_14156CA70
{
    void* pVtbl;
    void* pRefs;
    const char* pMonths;                    // 0x10

    StreamIter_14156CA70 GetMonthName(StreamIter_14156CA70 first, StreamIter_14156CA70 last, void* pBase, int& nState, tm_14156CA70* pTime) const;
};

// 0x000000014156CA70
StreamIter_14156CA70 TimeGet_14156CA70::GetMonthName(StreamIter_14156CA70 first, StreamIter_14156CA70 last, void* pBase, int& nState, tm_14156CA70* pTime) const
{
    int nNum = sub_0000000141548C4C(first, last, 0, pMonths);
    if (nNum < 0)
        nState |= 2;
    else
        pTime->tm_mon = nNum >> 1;
    return first;
}
