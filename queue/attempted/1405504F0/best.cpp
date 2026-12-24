// A 128-byte element that starts with an index into the rank table below.
struct Element_1405504F0
{
    int nIndex;                             // 0x00
    char pad04[0x80 - 0x04];
};
extern const int g_000000014164CD90[];   // 0x000000014164CD90

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1405504F0* Median3_1405504F0(const Element_1405504F0* pA, const Element_1405504F0* pB, const Element_1405504F0* pC)
{
    if (g_000000014164CD90[pA->nIndex] < g_000000014164CD90[pB->nIndex])
    {
        if (g_000000014164CD90[pB->nIndex] < g_000000014164CD90[pC->nIndex])
            return pB;
        else if (g_000000014164CD90[pA->nIndex] < g_000000014164CD90[pC->nIndex])
            return pC;
        else
            return pA;
    }
    else if (g_000000014164CD90[pA->nIndex] < g_000000014164CD90[pC->nIndex])
        return pA;
    else if (g_000000014164CD90[pB->nIndex] < g_000000014164CD90[pC->nIndex])
        return pC;
    return pB;
}

__forceinline const Element_1405504F0* Ninther_1405504F0(const Element_1405504F0* pFirst, const Element_1405504F0* pMid, const Element_1405504F0* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1405504F0* p1 = Median3_1405504F0(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_1405504F0* p2 = Median3_1405504F0(pMid - nStep, pMid, pMid + nStep);
    const Element_1405504F0* p3 = Median3_1405504F0(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1405504F0(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by their rank in the table, as 0x1401A12A0 does.
// 0x00000001405504F0
const Element_1405504F0* sub_00000001405504F0(const Element_1405504F0* pFirst, const Element_1405504F0* pLast)
{
    const Element_1405504F0* pMid = pFirst + (pLast - pFirst) / 2;
    return Ninther_1405504F0(pFirst, pMid, pLast - 1);
}
