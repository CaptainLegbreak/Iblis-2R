// The heap-sort fallback of std::sort on unsigned ints (the older standard library's form): builds a max-heap over the
// range, then pops it into sorted order.

inline void PushHeap_1408C5180(unsigned int* pFirst, long long nHole, long long nTop, unsigned int nValue)
{
    for (long long nIdx = (nHole - 1) >> 1; nTop < nHole && pFirst[nIdx] < nValue; nIdx = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = nValue;
}

inline void AdjustHeap_1408C5180(unsigned int* pFirst, long long nHole, long long nBottom, unsigned int nValue)
{
    long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (pFirst[nIdx] < pFirst[nIdx - 1])
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }
    PushHeap_1408C5180(pFirst, nHole, nTop, nValue);
}

// 0x00000001408C5180
void sub_00000001408C5180(unsigned int* pFirst, unsigned int* pLast)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        long long nHole = (nCount >> 1) - 1;
        for (;;)
        {
            AdjustHeap_1408C5180(pFirst, nHole, nCount, pFirst[nHole]);
            if (nHole == 0)
                break;
            --nHole;
        }
    }
    while (1 < nCount)
    {
        unsigned int nValue = pLast[-1];
        --pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1408C5180(pFirst, 0, nCount, nValue);
    }
}
