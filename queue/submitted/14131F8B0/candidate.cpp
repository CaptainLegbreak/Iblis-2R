extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Stats_1413205C0
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

inline unsigned char AtomicLoad(const unsigned char* p)
{
    const unsigned char n = *p;
    // non-original: the barrier stands for the atomic load of the sample byte, as in 0x1413205C0's own source.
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

// 0x00000001413205C0
static __declspec(noinline) void sub_00000001413205C0(const unsigned char* pSample, Stats_1413205C0* pStats, int nMode)
{
    Accumulate(&pStats->dAverage, &pStats->dMin, &pStats->dMax, &pStats->dTotal, (double)AtomicLoad(pSample), nMode);
}

struct Owner_14131F8B0
{
    char pad000[0xB8];
    Stats_1413205C0 tStats;             // 0xB8
    char pad0D8[0x120 - 0xD8];
    int nMode;                          // 0x120
    char pad124[0x179 - 0x124];
    unsigned char nSample;              // 0x179
    Stats_1413205C0 sub_000000014131F8B0();
};

// Returns the record so far and starts a new one from the current sample.
// 0x000000014131F8B0
Stats_1413205C0 Owner_14131F8B0::sub_000000014131F8B0()
{
    Stats_1413205C0* pStats = &tStats;
    const Stats_1413205C0 tOld = *pStats;
    pStats->dAverage = 0.0;
    pStats->dMin = 0.0;
    pStats->dMax = 0.0;
    pStats->dTotal = 0.0;
    sub_00000001413205C0(&nSample, pStats, nMode);
    return tOld;
}
