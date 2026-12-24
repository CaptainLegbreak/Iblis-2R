struct sub_000000014146A5F0_Duration
{
    long long nValue;
};

extern long long g_0000000141C38428[];   // 0x0000000141C38428

inline const unsigned long long& MinCount(const unsigned long long& a, const unsigned long long& b)
{
    return a < b ? a : b;
}

inline sub_000000014146A5F0_Duration SumDurations(const sub_000000014146A5F0_Duration* pFirst, const sub_000000014146A5F0_Duration* pLast)
{
    sub_000000014146A5F0_Duration tTotal = { 0 };
    for (; pFirst != pLast; ++pFirst)
        tTotal.nValue += pFirst->nValue;
    return tTotal;
}

struct sub_000000014146A5F0_Timer
{
    void* p00;
    unsigned int nCount;                            // 0x08

    sub_000000014146A5F0_Duration GetAverage() const;
};

// Sums the most recent frame times (at most seven) and converts the total from nanoseconds to milliseconds.
// 0x000000014146A5F0
sub_000000014146A5F0_Duration sub_000000014146A5F0_Timer::GetAverage() const
{
    unsigned long long nCountWide = nCount;
    unsigned long long nMax = 7;
    sub_000000014146A5F0_Duration tTotal = SumDurations(reinterpret_cast<const sub_000000014146A5F0_Duration*>(g_0000000141C38428), reinterpret_cast<const sub_000000014146A5F0_Duration*>(g_0000000141C38428) + MinCount(nCountWide, nMax));
    sub_000000014146A5F0_Duration tResult;
    tResult.nValue = tTotal.nValue / 1000000;
    return tResult;
}
