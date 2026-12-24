// An 8-byte element ordered by its second number, the highest first.
struct Element_14024FD50
{
    int nValue;                             // 0x00
    int nKey;                               // 0x04
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_14024FD50* Median3_14024FD50(const Element_14024FD50* pA, const Element_14024FD50* pB, const Element_14024FD50* pC)
{
    if (pA->nKey > pB->nKey)
    {
        if (pB->nKey > pC->nKey)
            return pB;
        else if (pA->nKey > pC->nKey)
            return pC;
        else
            return pA;
    }
    else if (pA->nKey > pC->nKey)
        return pA;
    else if (pB->nKey > pC->nKey)
        return pC;
    return pB;
}

__forceinline const Element_14024FD50* Ninther_14024FD50(const Element_14024FD50* pFirst, const Element_14024FD50* pMid, const Element_14024FD50* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_14024FD50* p1 = Median3_14024FD50(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_14024FD50* p2 = Median3_14024FD50(pMid - nStep, pMid, pMid + nStep);
    const Element_14024FD50* p3 = Median3_14024FD50(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_14024FD50(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1404D0390 does for integers.
// 0x000000014024FD50
const Element_14024FD50* sub_000000014024FD50(const Element_14024FD50* pFirst, const Element_14024FD50* pLast)
{
    const Element_14024FD50* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_14024FD50(pFirst, pMid, pLast);
}
