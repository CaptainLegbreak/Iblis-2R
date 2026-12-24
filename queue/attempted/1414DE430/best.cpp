struct StreamIter_1414DE430
{
    void* pStreambuf;
    unsigned long long nState;
};

struct tm_1414DE430
{
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
};

int sub_00000001414BA60C(StreamIter_1414DE430& first, StreamIter_1414DE430& last, unsigned long long nOffset, const char* pNames);   // 0x00000001414BA60C

struct TimeGet_1414DE430
{
    void* pVtbl;
    void* pRefs;
    const char* pMonths;                    // 0x10

    StreamIter_1414DE430 GetMonthName(StreamIter_1414DE430 first, StreamIter_1414DE430 last, void* pBase, int& nState, tm_1414DE430* pTime) const;
};

// 0x00000001414DE430
StreamIter_1414DE430 TimeGet_1414DE430::GetMonthName(StreamIter_1414DE430 first, StreamIter_1414DE430 last, void* pBase, int& nState, tm_1414DE430* pTime) const
{
    int nNum = sub_00000001414BA60C(first, last, 0, pMonths);
    if (nNum < 0)
        nState |= 2;
    else
        pTime->tm_mon = nNum >> 1;
    return first;
}
