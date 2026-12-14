// Running statistics over byte samples: average, minimum, maximum and a weighted count.
struct Stats_1413205C0
{
    double fAverage;
    double fMinimum;
    double fMaximum;
    double fCount;
};

// 0x00000001413205C0
void sub_00000001413205C0(const unsigned char* pSample, Stats_1413205C0* pStats, int nMode)
{
    double fValue = *pSample;
    if (pStats->fAverage != 0.0)
    {
        pStats->fAverage += fValue;
        pStats->fAverage *= 0.5;
    }
    else
        pStats->fAverage = fValue;
    if (pStats->fMinimum > fValue || pStats->fMinimum == 0.0)
        pStats->fMinimum = fValue;
    if (fValue > pStats->fMaximum)
        pStats->fMaximum = fValue;
    if (nMode == 1)
        pStats->fCount += fValue;
    else
        pStats->fCount += 1.0;
}
