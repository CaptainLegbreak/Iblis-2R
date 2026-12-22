// Folds one sample into a running record: a halving average, the smallest and largest non-zero sample, and a total that adds the sample itself in mode 1 and a count of one otherwise.
struct Stats_141320320
{
    double dAverage;                    // 0x00
    double dMin;                        // 0x08
    double dMax;                        // 0x10
    double dTotal;                      // 0x18
};

// 0x0000000141320320
void sub_0000000141320320(const unsigned char* pSample, Stats_141320320* pStats, int nMode)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        double dValue = (double)*pSample;
        if (pStats->dAverage == 0.0)
            pStats->dAverage = dValue;
        else
            pStats->dAverage = (pStats->dAverage + dValue) * 0.5;
        if (pStats->dMin > dValue || pStats->dMin == 0.0)
            pStats->dMin = dValue;
        if (dValue > pStats->dMax)
            pStats->dMax = dValue;
        double dTotal = pStats->dTotal;
        if (nMode != 1)
            dValue = 1.0;
        pStats->dTotal = dTotal + dValue;
    }();
}
