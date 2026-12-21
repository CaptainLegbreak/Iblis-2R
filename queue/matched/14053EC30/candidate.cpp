// Median of nine (Tukey's ninther) over a range of 64-bit unsigned values: the median of the medians of three
// evenly spaced triples. Returns a pointer to the chosen element.
__forceinline const unsigned long long* Median3_14053EC30(const unsigned long long* pA, const unsigned long long* pB, const unsigned long long* pC)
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

__forceinline const unsigned long long* Ninther_14053EC30(const unsigned long long* pFirst, const unsigned long long* pMid, const unsigned long long* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    const unsigned long long* p1 = Median3_14053EC30(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    const unsigned long long* p2 = Median3_14053EC30(pMid - nStep, pMid, pMid + nStep);
    const unsigned long long* p3 = Median3_14053EC30(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_14053EC30(p1, p2, p3);
}

// 0x000000014053EC30
const unsigned long long* sub_000000014053EC30(const unsigned long long* pFirst, const unsigned long long* pLast)
{
    const unsigned long long* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_14053EC30(pFirst, pMid, pLast);
}
