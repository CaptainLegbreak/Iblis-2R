struct Entry_1408D4530
{
    unsigned int nKey;
};

// Median of nine (Tukey's ninther) over a range of pointers to entries ordered by their first 32-bit key: the median of the medians of three
// evenly spaced triples. Returns a pointer to the chosen element.
__forceinline bool Less_1408D4530(const Entry_1408D4530* pA, const Entry_1408D4530* pB)
{
    return pA->nKey < pB->nKey;
}

__forceinline Entry_1408D4530* const* Median3_1408D4530(Entry_1408D4530* const* pA, Entry_1408D4530* const* pB, Entry_1408D4530* const* pC)
{ Entry_1408D4530* const* v_pA = pA;
    if (Less_1408D4530(*v_pA, *pB))
    {
        if (Less_1408D4530(*pB, *pC))
            return pB;
        else if (Less_1408D4530(*v_pA, *pC))
            return pC;
        else
            return v_pA;
    }
    else if (Less_1408D4530(*v_pA, *pC))
        return v_pA;
    else if (Less_1408D4530(*pB, *pC))
        return pC;
    return pB;
}

__forceinline Entry_1408D4530* const* Ninther_1408D4530(Entry_1408D4530* const* pFirst, Entry_1408D4530* const* pMid, Entry_1408D4530* const* pLast)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    Entry_1408D4530* const* p1 = Median3_1408D4530(pFirst, pFirst + nStep, pFirst + 2 * nStep);
    Entry_1408D4530* const* p2 = Median3_1408D4530(pMid - nStep, pMid, pMid + nStep);
    Entry_1408D4530* const* p3 = Median3_1408D4530(pLast - 2 * nStep, pLast - nStep, pLast);
    return Median3_1408D4530(p1, p2, p3);
}

// 0x00000001408D4530
Entry_1408D4530* const* sub_00000001408D4530(Entry_1408D4530* const* pFirst, Entry_1408D4530* const* pLast)
{
    Entry_1408D4530* const* pMid = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther_1408D4530(pFirst, pMid, pLast);
}
