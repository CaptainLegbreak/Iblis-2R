// A 16-byte element ordered by its unsigned unsigned long long at +0x00.
struct Element_140AFA890
{
    unsigned long long nKey;           // 0x00
    char pad08[0x10 - 0x08];
};

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_140AFA890* Median3_140AFA890(const Element_140AFA890* pA, const Element_140AFA890* pB, const Element_140AFA890* pC)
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

__forceinline const Element_140AFA890* Ninther_140AFA890(const Element_140AFA890* pFirst, const Element_140AFA890* pMid, const Element_140AFA890* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_140AFA890* p1 = Median3_140AFA890(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_140AFA890* p2 = Median3_140AFA890(pMid - nStep, pMid, pMid + nStep);
    const Element_140AFA890* p3 = Median3_140AFA890(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140AFA890(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by key, as 0x1401A12A0 does.
// 0x0000000140AFA890
const Element_140AFA890* sub_0000000140AFA890(const Element_140AFA890* pFirst, const Element_140AFA890* pLast)
{
    const Element_140AFA890* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140AFA890(pFirst, pMid, pLast);
}
