// An 8-byte element ordered by its second number, the highest first.
struct Element_140297390
{
    int nValue;                             // 0x00
    int nKey;                               // 0x04
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140297390* Median3_140297390(const Element_140297390* pA, const Element_140297390* pB, const Element_140297390* pC)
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

__forceinline const Element_140297390* Ninther_140297390(const Element_140297390* pFirst, const Element_140297390* pMid, const Element_140297390* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140297390* p1 = Median3_140297390(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140297390* p2 = Median3_140297390(pMid - nStep, pMid, pMid + nStep);
    const Element_140297390* p3 = Median3_140297390(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140297390(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x14053EC30 does for integers.
// 0x0000000140297390
const Element_140297390* sub_0000000140297390(const Element_140297390* pFirst, const Element_140297390* pLast)
{
    const Element_140297390* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140297390(pFirst, pMid, pLast);
}
