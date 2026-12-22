// An entry ordered by its first word.
struct Entry_140B3A650
{
    unsigned int nKey;                      // 0x00
    unsigned int nValue;                    // 0x04
};

// Median of nine (Tukey's ninther) over a range of eight-byte entries keyed by a 32-bit unsigned value:
// the median of the medians of three evenly spaced triples. Returns a pointer to the chosen element.
__forceinline const Entry_140B3A650* Median3_140B3A650(const Entry_140B3A650* pA, const Entry_140B3A650* pB, const Entry_140B3A650* pC)
{
    if (pA->nKey < pB->nKey)
    {
        if (pB->nKey < pC->nKey)
            return pB;
        else if (pA->nKey < pC->nKey)
            return pC;
        else
            return pA;
    }
    else if (pA->nKey < pC->nKey)
        return pA;
    else if (pB->nKey < pC->nKey)
        return pC;
    return pB;
}

__forceinline const Entry_140B3A650* Ninther_140B3A650(const Entry_140B3A650* pFirst, const Entry_140B3A650* pMid, const Entry_140B3A650* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Entry_140B3A650* p1 = Median3_140B3A650(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Entry_140B3A650* p2 = Median3_140B3A650(pMid - nStep, pMid, pMid + nStep);
    const Entry_140B3A650* p3 = Median3_140B3A650(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140B3A650(p1, p2, p3);
}

// 0x0000000140B3A650
const Entry_140B3A650* sub_0000000140B3A650(const Entry_140B3A650* pFirst, const Entry_140B3A650* pLast)
{
    const Entry_140B3A650* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140B3A650(pFirst, pMid, pLast);
}
