// A heap sort over 8-byte entries, ordered by the signed 16-bit key at +0x02 (std::sort's fallback: make the heap, then pop it).
struct Entry_1400E9660
{
    short nLow;                     // 0x00
    short nKey;                     // 0x02
    int nValue;                     // 0x04
};

struct Less_1400E9660
{
    bool operator()(const Entry_1400E9660& a, const Entry_1400E9660& b) const { return a.nKey < b.nKey; }
};

namespace
{
__forceinline void AdjustHeap_1400E9660(Entry_1400E9660* pFirst, long long nHole, long long nBottom, Entry_1400E9660&& tValue, Less_1400E9660 tLess)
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

__forceinline void MakeHeap_1400E9660(Entry_1400E9660* pFirst, Entry_1400E9660* pLast, Less_1400E9660 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_1400E9660 tValue = pFirst[nHole];
            AdjustHeap_1400E9660(pFirst, nHole, nCount, static_cast<Entry_1400E9660&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_1400E9660(Entry_1400E9660* pFirst, Entry_1400E9660* pLast, Less_1400E9660 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_1400E9660 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_1400E9660(pFirst, 0, nCount, static_cast<Entry_1400E9660&&>(tValue), tLess);
    }
}

// 0x00000001400E9660
void sub_00000001400E9660(Entry_1400E9660* pFirst, Entry_1400E9660* pLast, Less_1400E9660 tLess)
{
    MakeHeap_1400E9660(pFirst, pLast, tLess);
    SortHeap_1400E9660(pFirst, pLast, tLess);
}
