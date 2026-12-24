// A 16-byte element ordered by its float at +0x0C.
struct Element_1401A12A0
{
    char pad00[0x0C];
    float fKey;                             // 0x0C
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1401A12A0* Median3_1401A12A0(const Element_1401A12A0* pA, const Element_1401A12A0* pB, const Element_1401A12A0* pC)
{
    if (pA->fKey < pB->fKey)
    {
        if (pB->fKey < pC->fKey)
            return pB;
        else if (pA->fKey < pC->fKey)
            return pC;
        else
            return pA;
    }
    else if (pA->fKey < pC->fKey)
        return pA;
    else if (pB->fKey < pC->fKey)
        return pC;
    return pB;
}

__forceinline const Element_1401A12A0* Ninther_1401A12A0(const Element_1401A12A0* pFirst, const Element_1401A12A0* pMid, const Element_1401A12A0* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1401A12A0* p1 = Median3_1401A12A0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_1401A12A0* p2 = Median3_1401A12A0(pMid - nStep, pMid, pMid + nStep);
    const Element_1401A12A0* p3 = Median3_1401A12A0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1401A12A0(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1404D0390 does for integers.
// 0x00000001401A12A0
const Element_1401A12A0* sub_00000001401A12A0(const Element_1401A12A0* pFirst, const Element_1401A12A0* pLast)
{
    const Element_1401A12A0* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1401A12A0(pFirst, pMid, pLast);
}
