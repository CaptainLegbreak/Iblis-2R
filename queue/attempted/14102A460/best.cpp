extern const float g_0000000141822610;   // 0x0000000141822610

struct Range_14102A460
{
    float fMinSquared;      // 0x00
    float fMaxSquared;      // 0x04
    float fScaledSquared;   // 0x08
    int nIndex;             // 0x0C
    bool bSet;              // 0x10
};

// Builds the range from two distances: their squares, the second square scaled by a constant, no index, not set.
// 0x000000014102A460
Range_14102A460* sub_000000014102A460(Range_14102A460* pThis, float fMin, float fMax)
{
    float fMax2 = fMax * fMax;
    pThis->nIndex = -1;
    float fMin2 = fMin * fMin;
    pThis->bSet = false;
    pThis->fMaxSquared = fMax2;
    pThis->fScaledSquared = fMax2 * g_0000000141822610;
    pThis->fMinSquared = fMin2;
    return pThis;
}
