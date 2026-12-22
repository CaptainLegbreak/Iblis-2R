struct Entry_14041FE50
{
    unsigned int nKey;                      // 0x00
    unsigned int aPayload[4];               // 0x04
};

struct Less_14041FE50
{
    Less_14041FE50(const Less_14041FE50&) = default;    // declared: the class then passes the way the original does
    bool operator()(const Entry_14041FE50& a, const Entry_14041FE50& b) const { return a.nKey < b.nKey; }
};

// Sifts the hole at nHole down to a leaf and the value back up from there.
void sub_0000000140420060(Entry_14041FE50* pFirst, long long nHole, long long nBottom, Entry_14041FE50&& tValue, Less_14041FE50 tLess);   // 0x0000000140420060
// iblis: differs the comparator goes along as a fifth argument, which the function never reads; its own unit leaves it out

// The same, inlined into the sort (LTCG).
__forceinline void AdjustHeap_14041FE50(Entry_14041FE50* pFirst, long long nHole, long long nBottom, Entry_14041FE50&& tValue, Less_14041FE50 tLess)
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

__forceinline void MakeHeap_14041FE50(Entry_14041FE50* pFirst, Entry_14041FE50* pLast, Less_14041FE50 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_14041FE50 tValue = pFirst[nHole];
            sub_0000000140420060(pFirst, nHole, nCount, static_cast<Entry_14041FE50&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_14041FE50(Entry_14041FE50* pFirst, Entry_14041FE50* pLast, Less_14041FE50 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_14041FE50 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_14041FE50(pFirst, 0, nCount, static_cast<Entry_14041FE50&&>(tValue), tLess);
    }
}

// Sorts the entries by key with a heap.
// 0x000000014041FE50
void sub_000000014041FE50(Entry_14041FE50* pFirst, Entry_14041FE50* pLast, Less_14041FE50 tLess)
{
    MakeHeap_14041FE50(pFirst, pLast, tLess);
    SortHeap_14041FE50(pFirst, pLast, tLess);
}
