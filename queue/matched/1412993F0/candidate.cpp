// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total
// that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_14129AA20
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

// 0x000000014129AA20
static __declspec(noinline) void sub_000000014129AA20(const double* pSample, Stats_14129AA20* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, *pSample, nMode);
}

struct Object_1412993F0
{
    unsigned char aUnknown000[0xB8];
    Stats_14129AA20 tStats;                          // 0xB8
    unsigned char aUnknownD8[0x48];
    int nMode;                          // 0x120
    unsigned char aUnknown124[0x5C];
    double tValue;                        // 0x180

    Stats_14129AA20 sub_00000001412993F0();
};

// Hands out the record so far, clears it and starts the next one with the current value.
// 0x00000001412993F0
Stats_14129AA20 Object_1412993F0::sub_00000001412993F0()
{
    Stats_14129AA20* pStats = &tStats;
    const Stats_14129AA20 tStats = *pStats;
    pStats->Reset();
    sub_000000014129AA20(&tValue, pStats, nMode);
    return tStats;
}
