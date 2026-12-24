struct Entry_140BDD270
{
    char unk0x00[0x40];
    unsigned long long nKey;                // 0x40
    char unk0x48[0x10];
};

inline Entry_140BDD270* Median(Entry_140BDD270* const& pA, Entry_140BDD270* const& pB, Entry_140BDD270* const& pC)
{
    if (pA->nKey > pB->nKey)
    {
        if (pB->nKey > pC->nKey)
            return pB;
        if (pA->nKey > pC->nKey)
            return pC;
        return pA;
    }
    if (pA->nKey > pC->nKey)
        return pA;
    if (pB->nKey > pC->nKey)
        return pC;
    return pB;
}

// Picks the pivot for a descending sort by key: the median of three medians of three.
// 0x0000000140BDD270
Entry_140BDD270* sub_0000000140BDD270(Entry_140BDD270* pFirst, Entry_140BDD270* pEnd)
{
    Entry_140BDD270* pMiddle = pFirst + (pEnd - pFirst) / 2;
    --pEnd;
    __int64 nStep = (pEnd - pFirst + 1) / 8;
    __int64 nTwo = 2 * nStep;
    pFirst = Median(pFirst, pFirst + nStep, pFirst + nTwo);
    pMiddle = Median(pMiddle - nStep, pMiddle, pMiddle + nStep);
    pEnd = Median(pEnd - nTwo, pEnd - nStep, pEnd);
    return Median(pFirst, pMiddle, pEnd);
}
