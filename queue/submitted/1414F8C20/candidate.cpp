struct sub_00000001414F8C20_Duration
{
    long long nValue;
};

extern long long g_0000000141D27638[];   // 0x0000000141D27638

inline const unsigned long long& MinCount(const unsigned long long& a, const unsigned long long& b)
{
    return a < b ? a : b;
}

inline sub_00000001414F8C20_Duration SumDurations(const sub_00000001414F8C20_Duration* pFirst, const sub_00000001414F8C20_Duration* pLast)
{
    sub_00000001414F8C20_Duration tTotal = { 0 };
    for (; pFirst != pLast; ++pFirst)
        tTotal.nValue += pFirst->nValue;
    return tTotal;
}

struct sub_00000001414F8C20_Timer
{
    void* p00;
    unsigned int nCount;                            // 0x08

    sub_00000001414F8C20_Duration GetAverage() const;
};

// Sums the most recent frame times (at most seven) and converts the total from nanoseconds to milliseconds.
// 0x00000001414F8C20
sub_00000001414F8C20_Duration sub_00000001414F8C20_Timer::GetAverage() const
{
    unsigned long long nCountWide = nCount;
    unsigned long long nMax = 7;
    sub_00000001414F8C20_Duration tTotal = SumDurations(reinterpret_cast<const sub_00000001414F8C20_Duration*>(g_0000000141D27638), reinterpret_cast<const sub_00000001414F8C20_Duration*>(g_0000000141D27638) + MinCount(nCountWide, nMax));
    sub_00000001414F8C20_Duration tResult;
    tResult.nValue = tTotal.nValue / 1000000;
    return tResult;
}
