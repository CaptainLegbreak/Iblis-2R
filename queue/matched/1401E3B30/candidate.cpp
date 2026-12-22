// A 16-byte element ordered by its float at +0x0C.
struct Element_1401E3B30
{
    char pad00[0x0C];
    float fKey;                             // 0x0C
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1401E3B30* Median3_1401E3B30(const Element_1401E3B30* pA, const Element_1401E3B30* pB, const Element_1401E3B30* pC)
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

__forceinline const Element_1401E3B30* Ninther_1401E3B30(const Element_1401E3B30* pFirst, const Element_1401E3B30* pMid, const Element_1401E3B30* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1401E3B30* p1 = Median3_1401E3B30(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_1401E3B30* p2 = Median3_1401E3B30(pMid - nStep, pMid, pMid + nStep);
    const Element_1401E3B30* p3 = Median3_1401E3B30(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1401E3B30(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x14053EC30 does for integers.
// 0x00000001401E3B30
const Element_1401E3B30* sub_00000001401E3B30(const Element_1401E3B30* pFirst, const Element_1401E3B30* pLast)
{
    const Element_1401E3B30* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1401E3B30(pFirst, pMid, pLast);
}
