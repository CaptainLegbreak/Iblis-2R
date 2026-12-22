// Picks a sort pivot by the median of nine: the medians of three spread-out triples at the start, middle and end of
// the range, then the median of those three. Elements are signed ints.

static inline int* Median3_1401B52B0(int* pA, int* pB, int* pC)
{
    int* pResult;
    if (*pA < *pB)
    {
        if (*pB < *pC)
            pResult = pB;
        else if (*pA < *pC)
            pResult = pC;
        else
            pResult = pA;
    }
    else if (*pA < *pC)
        pResult = pA;
    else if (*pB < *pC)
        pResult = pC;
    else
        pResult = pB;
    return pResult;
}

// 0x00000001401B52B0
int* sub_00000001401B52B0(int* pFirst, int* pEnd)
{
    int* pLast = pEnd - 1;
    int* pMid = pFirst + (pEnd - pFirst) / 2;
    const long long nStep = (pLast - pFirst + 1) / 8;
    const long long nTwoStep = nStep << 1;
    int* p1 = Median3_1401B52B0(pFirst, pFirst + nStep, pFirst + nTwoStep);
    int* p2 = Median3_1401B52B0(pMid - nStep, pMid, pMid + nStep);
    int* p3 = Median3_1401B52B0(pLast - nTwoStep, pLast - nStep, pLast);
    return Median3_1401B52B0(p1, p2, p3);
}

