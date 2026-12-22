// A 40-byte element ordered by its integer key (int) at +0x10.
struct Element_1404BEAC0
{
    char pad00[0x10];
    int nKey;                          // 0x10
    char pad14[0x28 - 0x14];
};

// Orders elements by key, largest first.
struct Greater_1404BEAC0
{
    bool operator()(const Element_1404BEAC0* pA, const Element_1404BEAC0* pB) const { return pA->nKey > pB->nKey; }
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1404BEAC0* const& Median3_1404BEAC0(const Element_1404BEAC0* const& pA, const Element_1404BEAC0* const& pB, const Element_1404BEAC0* const& pC, Greater_1404BEAC0 tPred)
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

__forceinline const Element_1404BEAC0* Ninther_1404BEAC0(const Element_1404BEAC0* pFirst, const Element_1404BEAC0* pMid, const Element_1404BEAC0* pLast, Greater_1404BEAC0 tPred)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1404BEAC0* p1 = Median3_1404BEAC0(pFirst, pFirst + nStep, pFirst + 2 * nStep, tPred);
    const Element_1404BEAC0* p2 = Median3_1404BEAC0(pMid - nStep, pMid, pMid + nStep, tPred);
    const Element_1404BEAC0* p3 = Median3_1404BEAC0(pLast - 2 * nStep, pLast - nStep, pLast, tPred);
    return Median3_1404BEAC0(p1, p2, p3, tPred);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1401E3B30 does.
// 0x00000001404BEAC0
const Element_1404BEAC0* sub_00000001404BEAC0(const Element_1404BEAC0* pFirst, const Element_1404BEAC0* pLast)
{
    const Element_1404BEAC0* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1404BEAC0(pFirst, pMid, pLast, Greater_1404BEAC0());
}
