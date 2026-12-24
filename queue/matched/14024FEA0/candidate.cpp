// A heap sort over (id, key) pairs, largest key first (std::sort's fallback: make the heap, then pop it).
struct Entry_14024FEA0
{
    short nId;                      // 0x00
    int nKey;                       // 0x04

    Entry_14024FEA0(const Entry_14024FEA0&) = default;
    Entry_14024FEA0& operator=(const Entry_14024FEA0& tOther)
    {
        nId = tOther.nId;
        nKey = tOther.nKey;
        return *this;
    }
};

struct Less_14024FEA0
{
    bool operator()(const Entry_14024FEA0& a, const Entry_14024FEA0& b) const { return a.nKey > b.nKey; }
};

namespace
{
__forceinline void AdjustHeap_14024FEA0(Entry_14024FEA0* pFirst, long long nHole, long long nBottom, Entry_14024FEA0&& tValue, Less_14024FEA0 tLess)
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

__forceinline void MakeHeap_14024FEA0(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, Less_14024FEA0 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_14024FEA0 tValue = pFirst[nHole];
            AdjustHeap_14024FEA0(pFirst, nHole, nCount, static_cast<Entry_14024FEA0&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_14024FEA0(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, Less_14024FEA0 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_14024FEA0 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_14024FEA0(pFirst, 0, nCount, static_cast<Entry_14024FEA0&&>(tValue), tLess);
    }
}

// 0x000000014024FEA0
void sub_000000014024FEA0(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, Less_14024FEA0 tLess)
{
    MakeHeap_14024FEA0(pFirst, pLast, tLess);
    SortHeap_14024FEA0(pFirst, pLast, tLess);
}
