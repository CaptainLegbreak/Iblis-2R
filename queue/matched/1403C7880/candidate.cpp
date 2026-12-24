struct Entry_1403C7880
{
    unsigned int nKey;                      // 0x00
    unsigned int aPayload[4];               // 0x04
};

struct Less_1403C7880
{
    Less_1403C7880(const Less_1403C7880&) = default;    // declared: the class then passes the way the original does
    bool operator()(const Entry_1403C7880& a, const Entry_1403C7880& b) const { return a.nKey < b.nKey; }
};

// Sifts the hole at nHole down to a leaf and the value back up from there.
void sub_00000001403C7A90(Entry_1403C7880* pFirst, long long nHole, long long nBottom, Entry_1403C7880&& tValue, Less_1403C7880 tLess);   // 0x00000001403C7A90
// iblis: differs the comparator goes along as a fifth argument, which the function never reads; its own unit leaves it out

// The same, inlined into the sort (LTCG).
__forceinline void AdjustHeap_1403C7880(Entry_1403C7880* pFirst, long long nHole, long long nBottom, Entry_1403C7880&& tValue, Less_1403C7880 tLess)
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

__forceinline void MakeHeap_1403C7880(Entry_1403C7880* pFirst, Entry_1403C7880* pLast, Less_1403C7880 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1403C7880 tValue = pFirst[nHole];
            sub_00000001403C7A90(pFirst, nHole, nCount, static_cast<Entry_1403C7880&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1403C7880(Entry_1403C7880* pFirst, Entry_1403C7880* pLast, Less_1403C7880 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1403C7880 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1403C7880(pFirst, 0, nCount, static_cast<Entry_1403C7880&&>(tValue), tLess);
    }
}

// Sorts the entries by key with a heap.
// 0x00000001403C7880
void sub_00000001403C7880(Entry_1403C7880* pFirst, Entry_1403C7880* pLast, Less_1403C7880 tLess)
{
    MakeHeap_1403C7880(pFirst, pLast, tLess);
    SortHeap_1403C7880(pFirst, pLast, tLess);
}
