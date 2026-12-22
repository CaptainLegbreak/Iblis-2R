// An 8-byte element ordered by its short at +0x02.
struct Element_140105BA0
{
    short nUnk00;
    short fKey;                             // 0x02
    int nUnk04;
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140105BA0* Median3_140105BA0(const Element_140105BA0* pA, const Element_140105BA0* pB, const Element_140105BA0* pC)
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

__forceinline const Element_140105BA0* Ninther_140105BA0(const Element_140105BA0* pFirst, const Element_140105BA0* pMid, const Element_140105BA0* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140105BA0* p1 = Median3_140105BA0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140105BA0* p2 = Median3_140105BA0(pMid - nStep, pMid, pMid + nStep);
    const Element_140105BA0* p3 = Median3_140105BA0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140105BA0(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, ported from 0x1401E3B30.
// 0x0000000140105BA0
const Element_140105BA0* sub_0000000140105BA0(const Element_140105BA0* pFirst, const Element_140105BA0* pLast)
{
    const Element_140105BA0* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140105BA0(pFirst, pMid, pLast);
}
