// A 40-byte element ordered by its integer key (int) at +0x10.
struct Element_140472D20
{
    char pad00[0x10];
    int nKey;                          // 0x10
    char pad14[0x28 - 0x14];
};

// Orders elements by key, largest first.
struct Greater_140472D20
{
    bool operator()(const Element_140472D20* pA, const Element_140472D20* pB) const { return pA->nKey > pB->nKey; }
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140472D20* const& Median3_140472D20(const Element_140472D20* const& pA, const Element_140472D20* const& pB, const Element_140472D20* const& pC, Greater_140472D20 tPred)
{
    if (tPred(pA, pB))
    {
        if (tPred(pB, pC))
            return pB;
        else if (tPred(pA, pC))
            return pC;
        else
            return pA;
    }
    else if (tPred(pA, pC))
        return pA;
    else if (tPred(pB, pC))
        return pC;
    return pB;
}

__forceinline const Element_140472D20* Ninther_140472D20(const Element_140472D20* pFirst, const Element_140472D20* pMid, const Element_140472D20* pLast, Greater_140472D20 tPred)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140472D20* p1 = Median3_140472D20(pFirst, pFirst + nStep, pFirst + 2 * nStep, tPred);
    const Element_140472D20* p2 = Median3_140472D20(pMid - nStep, pMid, pMid + nStep, tPred);
    const Element_140472D20* p3 = Median3_140472D20(pLast - 2 * nStep, pLast - nStep, pLast, tPred);
    return Median3_140472D20(p1, p2, p3, tPred);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1401A12A0 does.
// 0x0000000140472D20
const Element_140472D20* sub_0000000140472D20(const Element_140472D20* pFirst, const Element_140472D20* pLast)
{
    const Element_140472D20* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140472D20(pFirst, pMid, pLast, Greater_140472D20());
}
