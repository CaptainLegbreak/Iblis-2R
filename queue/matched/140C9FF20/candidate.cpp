struct Entry_140C9FF20
{
    char unk0x00[0x10];
    unsigned int nKey;                      // 0x10
    char unk0x14[0x130];
};

inline Entry_140C9FF20* Median(Entry_140C9FF20* const& pA, Entry_140C9FF20* const& pB, Entry_140C9FF20* const& pC)
{
    if (pA->nKey < pB->nKey)
    {
        if (pB->nKey < pC->nKey)
            return pB;
        if (pA->nKey < pC->nKey)
            return pC;
        return pA;
    }
    if (pA->nKey < pC->nKey)
        return pA;
    if (pB->nKey < pC->nKey)
        return pC;
    return pB;
}

// Picks the pivot for a ascending sort by key: the median of three medians of three.
// 0x0000000140C9FF20
Entry_140C9FF20* sub_0000000140C9FF20(Entry_140C9FF20* pFirst, Entry_140C9FF20* pEnd)
{
    Entry_140C9FF20* pMiddle = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    __int64 nStep = (pEnd - pFirst + 1) / 8;
    __int64 nTwo = 2 * nStep;
    pFirst = Median(pFirst, pFirst + nStep, pFirst + nTwo);
    pMiddle = Median(pMiddle - nStep, pMiddle, pMiddle + nStep);
    pEnd = Median(pEnd - nTwo, pEnd - nStep, pEnd);
    return Median(pFirst, pMiddle, pEnd);
}
