// A heap sort over key pointers ordered by 0x140AF7430 (std::sort's fallback: make the heap, then pop it).
struct Key_0000000140AF7430;
bool sub_0000000140AF7430(const Key_0000000140AF7430* pLeft, const Key_0000000140AF7430* pRight);   // 0x0000000140AF7430

typedef Key_0000000140AF7430* Entry_140AF80D0;

struct Less_140AF80D0
{
    bool operator()(const Entry_140AF80D0& a, const Entry_140AF80D0& b) const { return sub_0000000140AF7430(a, b); }
};

namespace
{
__forceinline void AdjustHeap_140AF80D0(Entry_140AF80D0* pFirst, long long nHole, long long nBottom, Entry_140AF80D0&& tValue, Less_140AF80D0 tLess)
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

__forceinline void MakeHeap_140AF80D0(Entry_140AF80D0* pFirst, Entry_140AF80D0* pLast, Less_140AF80D0 tLess)
{
    long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            Entry_140AF80D0 tValue = pFirst[nHole];
            AdjustHeap_140AF80D0(pFirst, nHole, nCount, static_cast<Entry_140AF80D0&&>(tValue), tLess);
            if (nHole == 0)
                break;
        }
    }
}

__forceinline void SortHeap_140AF80D0(Entry_140AF80D0* pFirst, Entry_140AF80D0* pLast, Less_140AF80D0 tLess)
{
    long long nCount = pLast - pFirst;
    while (nCount > 1)
    {
        --pLast;
        Entry_140AF80D0 tValue = *pLast;
        *pLast = *pFirst;
        nCount = pLast - pFirst;
        AdjustHeap_140AF80D0(pFirst, 0, nCount, static_cast<Entry_140AF80D0&&>(tValue), tLess);
    }
}

// 0x0000000140AF80D0
void sub_0000000140AF80D0(Entry_140AF80D0* pFirst, Entry_140AF80D0* pLast, Less_140AF80D0 tLess)
{
    MakeHeap_140AF80D0(pFirst, pLast, tLess);
    SortHeap_140AF80D0(pFirst, pLast, tLess);
}
