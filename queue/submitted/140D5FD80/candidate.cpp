// A 12-byte element ordered by its leading float.
struct Element_140D5FD80
{
    float fKey;                             // 0x00
    char pad04[0x0C - 0x04];
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140D5FD80* Median3_140D5FD80(const Element_140D5FD80* pA, const Element_140D5FD80* pB, const Element_140D5FD80* pC)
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

__forceinline const Element_140D5FD80* Ninther_140D5FD80(const Element_140D5FD80* pFirst, const Element_140D5FD80* pMid, const Element_140D5FD80* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140D5FD80* p1 = Median3_140D5FD80(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140D5FD80* p2 = Median3_140D5FD80(pMid - nStep, pMid, pMid + nStep);
    const Element_140D5FD80* p3 = Median3_140D5FD80(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140D5FD80(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1401E3B30 does for 16-byte elements.
// 0x0000000140D5FD80
const Element_140D5FD80* sub_0000000140D5FD80(const Element_140D5FD80* pFirst, const Element_140D5FD80* pLast)
{
    const Element_140D5FD80* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140D5FD80(pFirst, pMid, pLast);
}
