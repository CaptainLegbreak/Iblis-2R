// Median of nine (Tukey's ninther) over a range of 32-bit unsigned values: the median of the medians of three
// evenly spaced triples. Returns a pointer to the chosen element.
__forceinline const unsigned int* Median3_1408C5040(const unsigned int* pA, const unsigned int* pB, const unsigned int* pC)
{
    if (*pA < *pB)
    {
        if (*pB < *pC)
            return pB;
        else if (*pA < *pC)
            return pC;
        else
            return pA;
    }
    else if (*pA < *pC)
        return pA;
    else if (*pB < *pC)
        return pC;
    return pB;
}

__forceinline const unsigned int* Ninther_1408C5040(const unsigned int* pFirst, const unsigned int* pMid, const unsigned int* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const unsigned int* p1 = Median3_1408C5040(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const unsigned int* p2 = Median3_1408C5040(pMid - nStep, pMid, pMid + nStep);
    const unsigned int* p3 = Median3_1408C5040(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1408C5040(p1, p2, p3);
}

// 0x00000001408C5040
const unsigned int* sub_00000001408C5040(const unsigned int* pFirst, const unsigned int* pLast)
{
    const unsigned int* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1408C5040(pFirst, pMid, pLast);
}
