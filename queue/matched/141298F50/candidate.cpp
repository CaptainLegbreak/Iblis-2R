// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141299930
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18

    void Reset()
    {
        dAverage = 0.0;
        dMin = 0.0;
        dMax = 0.0;
        dTotal = 0.0;
    }
};

// The fold itself, over the record's four values.
inline void Accumulate(double* pAverage, double* pMin, double* pMax, double* pTotal, double dValue, int nMode)
{
    if (*pAverage == 0.0)
        *pAverage = dValue;
    else
        *pAverage = (*pAverage + dValue) * 0.5;
    if (*pMin > dValue || *pMin == 0.0)
        *pMin = dValue;
    if (dValue > *pMax)
        *pMax = dValue;
    double dTotal = *pTotal;
    if (nMode != 1)
        dValue = 1.0;
    *pTotal = dTotal + dValue;
}

// 0x0000000141299930
static __declspec(noinline) void sub_0000000141299930(const unsigned long long* pSample, Stats_141299930* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)*pSample, nMode);
}

struct Object_141298F50
{
    unsigned char aUnknown000[0xB8];
    Stats_141299930 tStats;                          // 0xB8
    unsigned char aUnknownD8[0x48];
    int nMode;                          // 0x120
    unsigned char aUnknown124[0x5C];
    unsigned long long tValue;                        // 0x180

    Stats_141299930 sub_0000000141298F50();
};

// Hands out the record so far, clears it and starts the next one with the current value.
// 0x0000000141298F50
Stats_141299930 Object_141298F50::sub_0000000141298F50()
{
    Stats_141299930* pStats = &tStats;
    const Stats_141299930 tStats = *pStats;
    pStats->Reset();
    sub_0000000141299930(&tValue, pStats, nMode);
    return tStats;
}
