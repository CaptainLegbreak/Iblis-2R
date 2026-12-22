// Picks a sort pivot by the median of nine: the medians of three spread-out triples at the start, middle and end of
// the range, then the median of those three. Elements order by their signed key at +4.

struct Element_140297390
{
    int nValue;                           // 0x00
    int nKey;                             // 0x04
};

static __forceinline Element_140297390* Median3_140297390(Element_140297390* pA, Element_140297390* pB, Element_140297390* pC)
{
    Element_140297390* pResult;
    if (pA->nKey < pB->nKey)
    {
        if (pB->nKey < pC->nKey)
            pResult = pB;
        else if (pA->nKey < pC->nKey)
            pResult = pC;
        else
            pResult = pA;
    }
    else if (pA->nKey < pC->nKey)
        pResult = pA;
    else if (pB->nKey < pC->nKey)
        pResult = pC;
    else
        pResult = pB;
    return pResult;
}

static __forceinline Element_140297390* GuessMedian_140297390(Element_140297390* pFirst, Element_140297390* pMid, Element_140297390* pLast)
{
    const long long nCount = pLast - pFirst;
    const long long nStep = (nCount + 1) / 8;
    const long long nTwoStep = nStep << 1;
    Element_140297390* p1 = Median3_140297390(pFirst, pFirst + nStep, pFirst + nTwoStep);
    Element_140297390* p2 = Median3_140297390(pMid - nStep, pMid, pMid + nStep);
    Element_140297390* p3 = Median3_140297390(pLast - nTwoStep, pLast - nStep, pLast);
    return Median3_140297390(p1, p2, p3);
}

// 0x0000000140297390
Element_140297390* sub_0000000140297390(Element_140297390* pFirst, Element_140297390* pEnd)
{
    Element_140297390* pMid = pFirst + (pEnd - pFirst) / 2;
    return GuessMedian_140297390(pFirst, pMid, pEnd - 1);
}
