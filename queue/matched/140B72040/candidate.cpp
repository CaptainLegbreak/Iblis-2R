// A heap sort over key pointers ordered by 0x140B713A0 (std::sort's fallback: make the heap, then pop it).
struct Key_0000000140B713A0;
bool sub_0000000140B713A0(const Key_0000000140B713A0* pLeft, const Key_0000000140B713A0* pRight);   // 0x0000000140B713A0

typedef Key_0000000140B713A0* Entry_140B72040;

struct Less_140B72040
{
    bool operator()(const Entry_140B72040& a, const Entry_140B72040& b) const { return sub_0000000140B713A0(a, b); }
};

namespace
{
__forceinline void AdjustHeap_140B72040(Entry_140B72040* pFirst, long long nHole, long long nBottom, Entry_140B72040&& tValue, Less_140B72040 tLess)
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

__forceinline void MakeHeap_140B72040(Entry_140B72040* pFirst, Entry_140B72040* pLast, Less_140B72040 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_140B72040 tValue = pFirst[nHole];
            AdjustHeap_140B72040(pFirst, nHole, nCount, static_cast<Entry_140B72040&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_140B72040(Entry_140B72040* pFirst, Entry_140B72040* pLast, Less_140B72040 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_140B72040 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_140B72040(pFirst, 0, nCount, static_cast<Entry_140B72040&&>(tValue), tLess);
    }
}

// 0x0000000140B72040
void sub_0000000140B72040(Entry_140B72040* pFirst, Entry_140B72040* pLast, Less_140B72040 tLess)
{
    MakeHeap_140B72040(pFirst, pLast, tLess);
    SortHeap_140B72040(pFirst, pLast, tLess);
}
