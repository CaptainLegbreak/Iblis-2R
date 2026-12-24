// A heap sort over ints, ascending (std::sort's fallback: make the heap, then pop it).
typedef int Entry_140177AA0;

struct Less_140177AA0
{
    bool operator()(const Entry_140177AA0& a, const Entry_140177AA0& b) const { return a < b; }
};

namespace
{
__forceinline void AdjustHeap_140177AA0(Entry_140177AA0* pFirst, long long nHole, long long nBottom, Entry_140177AA0&& tValue, Less_140177AA0 tLess)
{
    const long long nTop = nHole;
    long long nChild = 2 * nHole + 2;
    while (nChild < nBottom)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        pFirst[nHole] = pFirst[nChild];
        nHole = nChild;
        nChild = 2 * nChild + 2;
    }
    if (nChild == nBottom)
    {
        pFirst[nHole] = pFirst[nChild - 1];
        nHole = nChild - 1;
    }
    while (nHole > nTop)
    {
        const long long nParent = (nHole - 1) >> 1;
        if (!tLess(pFirst[nParent], tValue))
            break;
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
}

__forceinline void MakeHeap_140177AA0(Entry_140177AA0* pFirst, Entry_140177AA0* pLast, Less_140177AA0 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_140177AA0 tValue = pFirst[nHole];
            AdjustHeap_140177AA0(pFirst, nHole, nCount, static_cast<Entry_140177AA0&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_140177AA0(Entry_140177AA0* pFirst, Entry_140177AA0* pLast, Less_140177AA0 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_140177AA0 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_140177AA0(pFirst, 0, nCount, static_cast<Entry_140177AA0&&>(tValue), tLess);
    }
}

// 0x0000000140177AA0
void sub_0000000140177AA0(Entry_140177AA0* pFirst, Entry_140177AA0* pLast, Less_140177AA0 tLess)
{
    MakeHeap_140177AA0(pFirst, pLast, tLess);
    SortHeap_140177AA0(pFirst, pLast, tLess);
}
