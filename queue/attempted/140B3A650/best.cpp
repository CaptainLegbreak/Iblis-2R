// Picks a sort pivot by the median of nine: the medians of three spread-out triples at the start, middle and end of
// the range, then the median of those three. Elements order by their 32-bit key.

struct Element_140B3A650
{
    unsigned int nKey;                    // 0x00
    unsigned int nValue;                  // 0x04
};

static inline Element_140B3A650* Median3_140B3A650(Element_140B3A650* pA, Element_140B3A650* pB, Element_140B3A650* pC)
{
    Element_140B3A650* pResult;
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

// 0x0000000140B3A650
Element_140B3A650* sub_0000000140B3A650(Element_140B3A650* pFirst, Element_140B3A650* pEnd)
{
    Element_140B3A650* pLast = pEnd - 1;
    Element_140B3A650* pMid = pFirst + (pEnd - pFirst) / 2;
    const long long nStep = (pLast - pFirst + 1) / 8;
    const long long nTwoStep = nStep << 1;
    Element_140B3A650* p1 = Median3_140B3A650(pFirst, pFirst + nStep, pFirst + nTwoStep);
    Element_140B3A650* p2 = Median3_140B3A650(pMid - nStep, pMid, pMid + nStep);
    Element_140B3A650* p3 = Median3_140B3A650(pLast - nTwoStep, pLast - nStep, pLast);
    return Median3_140B3A650(p1, p2, p3);
}
