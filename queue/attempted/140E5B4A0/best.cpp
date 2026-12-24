// An element sorted by the low 32 bits.
struct RadixItem_140E5B4A0
{
    unsigned int nKey;              // 0x00
    unsigned int nValue;            // 0x04
};

// Counts for the three radix passes: 11 bits, 11 bits and the top 10 bits of the key.
struct RadixHistogram_140E5B4A0
{
    unsigned int aLow[2][0x8C0];    // 0x0000
    unsigned int aHigh[0x400];      // 0x4600
};

// Sorts [pBegin, pEnd) by key with a three-pass radix sort; the sorted items end up in pTemp.
// 0x0000000140E5B4A0
void sub_0000000140E5B4A0(RadixItem_140E5B4A0* pBegin, RadixItem_140E5B4A0* pEnd, RadixItem_140E5B4A0* pTemp)
{
    unsigned int nCount = (unsigned int)(pEnd - pBegin);
    if (!nCount)
        return;

    alignas(64) RadixHistogram_140E5B4A0 tHistogram = {};
    for (unsigned int i = 0; i < nCount; ++i)
    {
        unsigned int nKey = pBegin[i].nKey;
        ++tHistogram.aLow[0][nKey & 0x7FF];
        ++tHistogram.aLow[1][(nKey >> 11) & 0x7FF];
        ++tHistogram.aHigh[nKey >> 22];
    }

    unsigned int nSum = 0;
    for (unsigned int nPass = 0; nPass < 2; ++nPass)
    {
        unsigned int* pBuckets = &tHistogram.aLow[0][nPass * 0x8C0];
        unsigned int nRun = nSum;
        for (int i = 0; i < 0x800; ++i)
        {
            unsigned int nBucket = pBuckets[i];
            pBuckets[i] = nRun;
            nRun += nBucket;
        }
    }
    for (int i = 0; i < 0x400; ++i)
    {
        unsigned int nBucket = tHistogram.aHigh[i];
        tHistogram.aHigh[i] = nSum;
        nSum += nBucket;
    }

    for (unsigned int i = 0; i < nCount; ++i)
        pTemp[tHistogram.aLow[0][pBegin[i].nKey & 0x7FF]++] = pBegin[i];
    for (unsigned int i = 0; i < nCount; ++i)
        pBegin[tHistogram.aLow[1][(pTemp[i].nKey >> 11) & 0x7FF]++] = pTemp[i];
    for (unsigned int i = 0; i < nCount; ++i)
        pTemp[tHistogram.aHigh[pBegin[i].nKey >> 22]++] = pBegin[i];
}
