struct Stats_141320D30
{
    double dAverage;                        // 0x00
    double dMin;                            // 0x08
    double dMax;                            // 0x10
    double dTotal;                          // 0x18
};

// Folds one sample into the running stats: a halving average, min (0 means unset), max, and a total that adds the
// sample itself in mode 1 or counts it otherwise.
// 0x0000000141320D30
void sub_0000000141320D30(const int* pValue, Stats_141320D30* pStats, int nMode)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [&]() -> void
    {
        double dValue = (double)*pValue;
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
