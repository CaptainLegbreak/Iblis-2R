// A 20-byte element ordered by its int key at +0x00.
struct Element_140853DD0
{
    int nKey;                               // 0x00
    int aWords[4];                          // 0x04
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140853DD0* Median3_140853DD0(const Element_140853DD0* pA, const Element_140853DD0* pB, const Element_140853DD0* pC)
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

__forceinline const Element_140853DD0* Ninther_140853DD0(const Element_140853DD0* pFirst, const Element_140853DD0* pMid, const Element_140853DD0* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140853DD0* p1 = Median3_140853DD0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140853DD0* p2 = Median3_140853DD0(pMid - nStep, pMid, pMid + nStep);
    const Element_140853DD0* p3 = Median3_140853DD0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140853DD0(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, ported from 0x1401A12A0 and 0x1400E94F0.
// 0x0000000140853DD0
const Element_140853DD0* sub_0000000140853DD0(const Element_140853DD0* pFirst, const Element_140853DD0* pLast)
{
    const Element_140853DD0* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140853DD0(pFirst, pMid, pLast);
}
