// A heap sort over 16-byte (key, value) pairs, ascending by key (std::sort's fallback: make the heap, then pop it).
struct Entry_140B74950
{
    unsigned long long nKey;        // 0x00
    unsigned long long nValue;      // 0x08
};

struct Less_140B74950
{
    bool operator()(const Entry_140B74950& a, const Entry_140B74950& b) const { return a.nKey < b.nKey; }
};

namespace
{
__forceinline void AdjustHeap_140B74950(Entry_140B74950* pFirst, long long nHole, long long nBottom, Entry_140B74950&& tValue, Less_140B74950 tLess)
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

__forceinline void MakeHeap_140B74950(Entry_140B74950* pFirst, Entry_140B74950* pLast, Less_140B74950 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_140B74950 tValue = pFirst[nHole];
            AdjustHeap_140B74950(pFirst, nHole, nCount, static_cast<Entry_140B74950&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_140B74950(Entry_140B74950* pFirst, Entry_140B74950* pLast, Less_140B74950 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_140B74950 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_140B74950(pFirst, 0, nCount, static_cast<Entry_140B74950&&>(tValue), tLess);
    }
}

// 0x0000000140B74950
void sub_0000000140B74950(Entry_140B74950* pFirst, Entry_140B74950* pLast, Less_140B74950 tLess)
{
    MakeHeap_140B74950(pFirst, pLast, tLess);
    SortHeap_140B74950(pFirst, pLast, tLess);
}
