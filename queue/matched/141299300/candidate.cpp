extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Stats_14129A010
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

inline unsigned char AtomicLoad(const unsigned char* p)
{
    const unsigned char n = *p;
    // non-original: the barrier stands for the atomic load of the sample byte, as in 0x14129A010's own source.
    _ReadWriteBarrier();
    return n;
}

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

// 0x000000014129A010
static __declspec(noinline) void sub_000000014129A010(const unsigned char* pSample, Stats_14129A010* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)AtomicLoad(pSample), nMode);
}

struct Owner_141299300
{
    char pad000[0xB8];
    Stats_14129A010 tStats;             // 0xB8
    char pad0D8[0x120 - 0xD8];
    int nMode;                          // 0x120
    char pad124[0x179 - 0x124];
    unsigned char nSample;              // 0x179
    Stats_14129A010 sub_0000000141299300();
};

// Returns the record so far and starts a new one from the current sample.
// 0x0000000141299300
Stats_14129A010 Owner_141299300::sub_0000000141299300()
{
    Stats_14129A010* pStats = &tStats;
    const Stats_14129A010 tOld = *pStats;
    pStats->dAverage = 0.0;
    pStats->dMin = 0.0;
    pStats->dMax = 0.0;
    pStats->dTotal = 0.0;
    sub_000000014129A010(&nSample, pStats, nMode);
    return tOld;
}
