// A heap sort over 16-byte records, ascending by the float at +0xC (std::sort's fallback: make the heap, then pop it).
struct Entry_1401E3C80
{
    unsigned long long nValue;      // 0x00
    unsigned int nExtra;            // 0x08
    float fKey;                     // 0x0C
};

struct Less_1401E3C80
{
    bool operator()(const Entry_1401E3C80& a, const Entry_1401E3C80& b) const { return a.fKey < b.fKey; }
};

namespace
{
__forceinline void AdjustHeap_1401E3C80(Entry_1401E3C80* pFirst, long long nHole, long long nBottom, Entry_1401E3C80&& tValue, Less_1401E3C80 tLess)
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

__forceinline void MakeHeap_1401E3C80(Entry_1401E3C80* pFirst, Entry_1401E3C80* pLast, Less_1401E3C80 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1401E3C80 tValue = pFirst[nHole];
            AdjustHeap_1401E3C80(pFirst, nHole, nCount, static_cast<Entry_1401E3C80&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1401E3C80(Entry_1401E3C80* pFirst, Entry_1401E3C80* pLast, Less_1401E3C80 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1401E3C80 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1401E3C80(pFirst, 0, nCount, static_cast<Entry_1401E3C80&&>(tValue), tLess);
    }
}

// 0x00000001401E3C80
void sub_00000001401E3C80(Entry_1401E3C80* pFirst, Entry_1401E3C80* pLast, Less_1401E3C80 tLess)
{
    MakeHeap_1401E3C80(pFirst, pLast, tLess);
    SortHeap_1401E3C80(pFirst, pLast, tLess);
}
