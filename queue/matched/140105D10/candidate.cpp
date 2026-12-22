// A heap sort over 8-byte entries, ordered by the signed 16-bit key at +0x02 (std::sort's fallback: make the heap, then pop it).
struct Entry_140105D10
{
    short nLow;                     // 0x00
    short nKey;                     // 0x02
    int nValue;                     // 0x04
};

struct Less_140105D10
{
    bool operator()(const Entry_140105D10& a, const Entry_140105D10& b) const { return a.nKey < b.nKey; }
};

namespace
{
__forceinline void AdjustHeap_140105D10(Entry_140105D10* pFirst, long long nHole, long long nBottom, Entry_140105D10&& tValue, Less_140105D10 tLess)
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

__forceinline void MakeHeap_140105D10(Entry_140105D10* pFirst, Entry_140105D10* pLast, Less_140105D10 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_140105D10 tValue = pFirst[nHole];
            AdjustHeap_140105D10(pFirst, nHole, nCount, static_cast<Entry_140105D10&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_140105D10(Entry_140105D10* pFirst, Entry_140105D10* pLast, Less_140105D10 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_140105D10 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_140105D10(pFirst, 0, nCount, static_cast<Entry_140105D10&&>(tValue), tLess);
    }
}

// 0x0000000140105D10
void sub_0000000140105D10(Entry_140105D10* pFirst, Entry_140105D10* pLast, Less_140105D10 tLess)
{
    MakeHeap_140105D10(pFirst, pLast, tLess);
    SortHeap_140105D10(pFirst, pLast, tLess);
}
