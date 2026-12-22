// A heap sort over (id, key) pairs, largest key first (std::sort's fallback: make the heap, then pop it).
struct Entry_1402974E0
{
    short nId;                      // 0x00
    int nKey;                       // 0x04

    Entry_1402974E0(const Entry_1402974E0&) = default;
    Entry_1402974E0& operator=(const Entry_1402974E0& tOther)
    {
        nId = tOther.nId;
        nKey = tOther.nKey;
        return *this;
    }
};

struct Less_1402974E0
{
    bool operator()(const Entry_1402974E0& a, const Entry_1402974E0& b) const { return a.nKey > b.nKey; }
};

namespace
{
__forceinline void AdjustHeap_1402974E0(Entry_1402974E0* pFirst, long long nHole, long long nBottom, Entry_1402974E0&& tValue, Less_1402974E0 tLess)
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

__forceinline void MakeHeap_1402974E0(Entry_1402974E0* pFirst, Entry_1402974E0* pLast, Less_1402974E0 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1402974E0 tValue = pFirst[nHole];
            AdjustHeap_1402974E0(pFirst, nHole, nCount, static_cast<Entry_1402974E0&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1402974E0(Entry_1402974E0* pFirst, Entry_1402974E0* pLast, Less_1402974E0 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1402974E0 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1402974E0(pFirst, 0, nCount, static_cast<Entry_1402974E0&&>(tValue), tLess);
    }
}

// 0x00000001402974E0
void sub_00000001402974E0(Entry_1402974E0* pFirst, Entry_1402974E0* pLast, Less_1402974E0 tLess)
{
    MakeHeap_1402974E0(pFirst, pLast, tLess);
    SortHeap_1402974E0(pFirst, pLast, tLess);
}
