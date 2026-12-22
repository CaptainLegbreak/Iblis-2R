// A 20-byte element ordered by its int key at +0x00.
struct Element_1408C52D0
{
    int nKey;                               // 0x00
    int aWords[4];                          // 0x04
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1408C52D0* Median3_1408C52D0(const Element_1408C52D0* pA, const Element_1408C52D0* pB, const Element_1408C52D0* pC)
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

__forceinline const Element_1408C52D0* Ninther_1408C52D0(const Element_1408C52D0* pFirst, const Element_1408C52D0* pMid, const Element_1408C52D0* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1408C52D0* p1 = Median3_1408C52D0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_1408C52D0* p2 = Median3_1408C52D0(pMid - nStep, pMid, pMid + nStep);
    const Element_1408C52D0* p3 = Median3_1408C52D0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1408C52D0(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, ported from 0x1401E3B30 and 0x140105BA0.
// 0x00000001408C52D0
const Element_1408C52D0* sub_00000001408C52D0(const Element_1408C52D0* pFirst, const Element_1408C52D0* pLast)
{
    const Element_1408C52D0* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1408C52D0(pFirst, pMid, pLast);
}
