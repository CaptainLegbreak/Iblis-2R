struct Entry_140863030
{
    unsigned int nKey;
};

// Median of nine (Tukey's ninther) over a range of pointers to entries ordered by their first 32-bit key: the median of the medians of three
// evenly spaced triples. Returns a pointer to the chosen element.
__forceinline bool Less_140863030(const Entry_140863030* pA, const Entry_140863030* pB)
{
    return pA->nKey < pB->nKey;
}

__forceinline Entry_140863030* const* Median3_140863030(Entry_140863030* const* pA, Entry_140863030* const* pB, Entry_140863030* const* pC)
{ Entry_140863030* const* v_pA = pA;
    if (Less_140863030(*v_pA, *pB))
    {
        if (Less_140863030(*pB, *pC))
            return pB;
        else if (Less_140863030(*v_pA, *pC))
            return pC;
        else
            return v_pA;
    }
    else if (Less_140863030(*v_pA, *pC))
        return v_pA;
    else if (Less_140863030(*pB, *pC))
        return pC;
    return pB;
}

__forceinline Entry_140863030* const* Ninther_140863030(Entry_140863030* const* pFirst, Entry_140863030* const* pMid, Entry_140863030* const* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    Entry_140863030* const* p1 = Median3_140863030(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_140863030* const* p2 = Median3_140863030(pMid - nStep, pMid, pMid + nStep);
    Entry_140863030* const* p3 = Median3_140863030(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_140863030(p1, p2, p3);
}

// 0x0000000140863030
Entry_140863030* const* sub_0000000140863030(Entry_140863030* const* pFirst, Entry_140863030* const* pLast)
{
    Entry_140863030* const* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_140863030(pFirst, pMid, pLast);
}
