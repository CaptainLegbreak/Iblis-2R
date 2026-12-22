// An object ordered by its int at +0x88; the range holds pointers to such objects.
struct Object_140690C50
{
    char pad00[0x88];
    int nKey;                               // 0x88
};
typedef Object_140690C50* Element_140690C50;

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140690C50* Median3_140690C50(const Element_140690C50* pA, const Element_140690C50* pB, const Element_140690C50* pC)
{
    if ((*pA)->nKey < (*pB)->nKey)
    {
        if ((*pB)->nKey < (*pC)->nKey)
            return pB;
        else if ((*pA)->nKey < (*pC)->nKey)
            return pC;
        else
            return pA;
    }
    else if ((*pA)->nKey < (*pC)->nKey)
        return pA;
    else if ((*pB)->nKey < (*pC)->nKey)
        return pC;
    return pB;
}

__forceinline const Element_140690C50* Ninther_140690C50(const Element_140690C50* pFirst, const Element_140690C50* pMid, const Element_140690C50* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140690C50* p1 = Median3_140690C50(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140690C50* p2 = Median3_140690C50(pMid - nStep, pMid, pMid + nStep);
    const Element_140690C50* p3 = Median3_140690C50(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140690C50(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of object pointers ordered by the objects' key, as 0x1401E3B30 does.
// 0x0000000140690C50
const Element_140690C50* sub_0000000140690C50(const Element_140690C50* pFirst, const Element_140690C50* pLast)
{
    const Element_140690C50* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140690C50(pFirst, pMid, pLast);
}
