// A heap sort over unsigned ints, ascending (std::sort's fallback: make the heap, then pop it).
typedef unsigned int Entry_1408C5180;

struct Less_1408C5180
{
    bool operator()(const Entry_1408C5180& a, const Entry_1408C5180& b) const { return a < b; }
};

namespace
{
__forceinline void AdjustHeap_1408C5180(Entry_1408C5180* pFirst, long long nHole, long long nBottom, Entry_1408C5180&& tValue, Less_1408C5180 tLess)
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

__forceinline void MakeHeap_1408C5180(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, Less_1408C5180 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1408C5180 tValue = pFirst[nHole];
            AdjustHeap_1408C5180(pFirst, nHole, nCount, static_cast<Entry_1408C5180&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1408C5180(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, Less_1408C5180 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1408C5180 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1408C5180(pFirst, 0, nCount, static_cast<Entry_1408C5180&&>(tValue), tLess);
    }
}

// 0x00000001408C5180
void sub_00000001408C5180(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, Less_1408C5180 tLess)
{
    MakeHeap_1408C5180(pFirst, pLast, tLess);
    SortHeap_1408C5180(pFirst, pLast, tLess);
}
