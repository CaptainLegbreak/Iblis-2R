// A heap sort over ints, ascending (std::sort's fallback: make the heap, then pop it).
typedef int Entry_1401B53F0;

struct Less_1401B53F0
{
    bool operator()(const Entry_1401B53F0& a, const Entry_1401B53F0& b) const { return a < b; }
};

namespace
{
__forceinline void AdjustHeap_1401B53F0(Entry_1401B53F0* pFirst, long long nHole, long long nBottom, Entry_1401B53F0&& tValue, Less_1401B53F0 tLess)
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

__forceinline void MakeHeap_1401B53F0(Entry_1401B53F0* pFirst, Entry_1401B53F0* pLast, Less_1401B53F0 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1401B53F0 tValue = pFirst[nHole];
            AdjustHeap_1401B53F0(pFirst, nHole, nCount, static_cast<Entry_1401B53F0&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1401B53F0(Entry_1401B53F0* pFirst, Entry_1401B53F0* pLast, Less_1401B53F0 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1401B53F0 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1401B53F0(pFirst, 0, nCount, static_cast<Entry_1401B53F0&&>(tValue), tLess);
    }
}

// 0x00000001401B53F0
void sub_00000001401B53F0(Entry_1401B53F0* pFirst, Entry_1401B53F0* pLast, Less_1401B53F0 tLess)
{
    MakeHeap_1401B53F0(pFirst, pLast, tLess);
    SortHeap_1401B53F0(pFirst, pLast, tLess);
}
