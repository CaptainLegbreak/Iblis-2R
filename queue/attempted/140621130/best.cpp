// An object ordered by its int at +0x88; the range holds pointers to such objects.
struct Object_140621130
{
    char pad00[0x88];
    int nKey;                               // 0x88
};
typedef Object_140621130* Element_140621130;

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140621130* Median3_140621130(const Element_140621130* pA, const Element_140621130* pB, const Element_140621130* pC)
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

__forceinline const Element_140621130* Ninther_140621130(const Element_140621130* pFirst, const Element_140621130* pMid, const Element_140621130* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140621130* p1 = Median3_140621130(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140621130* p2 = Median3_140621130(pMid - nStep, pMid, pMid + nStep);
    const Element_140621130* p3 = Median3_140621130(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140621130(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of object pointers ordered by the objects' key, as 0x1401A12A0 does.
// 0x0000000140621130
const Element_140621130* sub_0000000140621130(const Element_140621130* pFirst, const Element_140621130* pLast)
{
    const Element_140621130* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140621130(pFirst, pMid, pLast);
}
