// The heap-sort fallback of std::sort on ints (the older standard library's form): builds a max-heap over the
// range, then pops it into sorted order.

inline void PushHeap_1401B53F0(int* pFirst, long long nHole, long long nTop, int nValue)
{
    for (long long nIdx = (nHole - 1) >> 1; nTop < nHole && pFirst[nIdx] < nValue; nIdx = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = nValue;
}

inline void AdjustHeap_1401B53F0(int* pFirst, long long nHole, long long nBottom, int nValue)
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
        pFirst[nHole] = pFirst[nBottom - 1];
        nHole = nBottom - 1;
    }
    PushHeap_1401B53F0(pFirst, nHole, nTop, nValue);
}

// 0x00000001401B53F0
void sub_00000001401B53F0(int* pFirst, int* pLast)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = nCount >> 1; 0 < nHole;)
        {
            --nHole;
            AdjustHeap_1401B53F0(pFirst, nHole, nCount, pFirst[nHole]);
        }
    }
    for (; 1 < pLast - pFirst;)
    {
        int nValue = pLast[-1];
        --pLast;
        *pLast = *pFirst;
        AdjustHeap_1401B53F0(pFirst, 0, pLast - pFirst, nValue);
    }
}
