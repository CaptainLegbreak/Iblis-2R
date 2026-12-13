// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141320860
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// 0x0000000141320860
void sub_0000000141320860(const unsigned int* pSample, Stats_141320860* pStats, int nMode)
{
    double dValue = (double)*pSample;
    pStats->dAverage = (pStats->dAverage == 0.0) ? dValue : (pStats->dAverage + dValue) * 0.5;
    double dMin = pStats->dMin;
    if (dMin > dValue || dMin == 0.0)
        pStats->dMin = dValue;
    if (dValue > pStats->dMax)
        pStats->dMax = dValue;
    double dTotal = pStats->dTotal;
    if (nMode != 1)
        dValue = 1.0;
    pStats->dTotal = dTotal + dValue;
}
