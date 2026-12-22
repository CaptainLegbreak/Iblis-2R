// A 16-byte element ordered by its unsigned unsigned long long at +0x00.
struct Element_140B74800
{
    unsigned long long nKey;           // 0x00
    char pad08[0x10 - 0x08];
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140B74800* Median3_140B74800(const Element_140B74800* pA, const Element_140B74800* pB, const Element_140B74800* pC)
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

__forceinline const Element_140B74800* Ninther_140B74800(const Element_140B74800* pFirst, const Element_140B74800* pMid, const Element_140B74800* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140B74800* p1 = Median3_140B74800(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140B74800* p2 = Median3_140B74800(pMid - nStep, pMid, pMid + nStep);
    const Element_140B74800* p3 = Median3_140B74800(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140B74800(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1401E3B30 does.
// 0x0000000140B74800
const Element_140B74800* sub_0000000140B74800(const Element_140B74800* pFirst, const Element_140B74800* pLast)
{
    const Element_140B74800* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140B74800(pFirst, pMid, pLast);
}
