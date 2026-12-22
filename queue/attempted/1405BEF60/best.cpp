// A 128-byte element that starts with an index into the rank table below.
struct Element_1405BEF60
{
    int nIndex;                             // 0x00
    char pad04[0x80 - 0x04];
};
extern const int g_0000000141739980[];   // 0x0000000141739980

// Median of three by key; returns a pointer to the chosen element.
__forceinline const Element_1405BEF60* Median3_1405BEF60(const Element_1405BEF60* pA, const Element_1405BEF60* pB, const Element_1405BEF60* pC)
{
    if (g_0000000141739980[pA->nIndex] < g_0000000141739980[pB->nIndex])
    {
        if (g_0000000141739980[pB->nIndex] < g_0000000141739980[pC->nIndex])
            return pB;
        else if (g_0000000141739980[pA->nIndex] < g_0000000141739980[pC->nIndex])
            return pC;
        else
            return pA;
    }
    else if (g_0000000141739980[pA->nIndex] < g_0000000141739980[pC->nIndex])
        return pA;
    else if (g_0000000141739980[pB->nIndex] < g_0000000141739980[pC->nIndex])
        return pC;
    return pB;
}

__forceinline const Element_1405BEF60* Ninther_1405BEF60(const Element_1405BEF60* pFirst, const Element_1405BEF60* pMid, const Element_1405BEF60* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const Element_1405BEF60* p1 = Median3_1405BEF60(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const Element_1405BEF60* p2 = Median3_1405BEF60(pMid - nStep, pMid, pMid + nStep);
    const Element_1405BEF60* p3 = Median3_1405BEF60(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1405BEF60(p1, p2, p3);
}

// Median of nine (Tukey's ninther) over a range of elements ordered by their rank in the table, as 0x1401E3B30 does.
// 0x00000001405BEF60
const Element_1405BEF60* sub_00000001405BEF60(const Element_1405BEF60* pFirst, const Element_1405BEF60* pLast)
{
    const Element_1405BEF60* pMid = pFirst + (pLast - pFirst) / 2;
    return Ninther_1405BEF60(pFirst, pMid, pLast - 1);
}
