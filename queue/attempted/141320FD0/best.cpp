// 0x0000000141320FD0  lane 2r-djd1
// Folds one sample into running statistics: a halving average, the minimum (an unset zero minimum takes the sample),
// the maximum, and a total that adds the sample itself in mode 1 or counts one otherwise.
struct Stats_141320FD0
{
    double fAverage;                            // 0x00
    double fMinimum;                            // 0x08
    double fMaximum;                            // 0x10
    double fTotal;                              // 0x18
};

// 0x0000000141320FD0
void sub_0000000141320FD0(const double* pSample, Stats_141320FD0* pStats, int nMode)
{
    double fSample = *pSample;
    if (pStats->fAverage == 0.0)
        pStats->fAverage = fSample;
    else
        pStats->fAverage = (pStats->fAverage + fSample) * 0.5;
    if (pStats->fMinimum > fSample || pStats->fMinimum == 0.0)
        pStats->fMinimum = fSample;
    if (fSample > pStats->fMaximum)
        pStats->fMaximum = fSample;
    if (nMode == 1)
        pStats->fTotal += fSample;
    else
        pStats->fTotal += 1.0;
}
