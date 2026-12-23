struct Object_14053E5D0
{
    char unk0x000[0x1F8];                   // 0x00
    int nOrder;                             // 0x1F8
};
struct Entry_14053E5D0
{
    Object_14053E5D0* pObject;              // 0x00
    void* pValue;                           // 0x08

    Entry_14053E5D0(const Entry_14053E5D0&) = default;
    Entry_14053E5D0& operator=(const Entry_14053E5D0& t) { pObject = t.pObject; pValue = t.pValue; return *this; }
};
struct Less
{
    bool operator()(Entry_14053E5D0 tLeft, Entry_14053E5D0 tRight) const { return tLeft.pObject->nOrder < tRight.pObject->nOrder; }
};
void sub_0000000140541090(Entry_14053E5D0* pFirst, long long nHole, long long nCount, Entry_14053E5D0& tValue, Less tLess);   // 0x0000000140541090
// iblis: differs the same object under the type this unit uses
template<class T, class L> inline void PromoteHeap(T* pFirst, long long nTop, long long nHole, const T& tValue, L tLess)
{
    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && tLess(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
template<class T, class L> inline void AdjustHeap(T* pFirst, long long nTop, long long nCount, long long nHole, const T& tValue, L tLess)
{
    long long nChild = 2 * nHole + 2;
    for (; nChild < nCount; nChild = 2 * nChild + 2)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        pFirst[nHole] = pFirst[nChild];
        nHole = nChild;
    }
    if (nChild == nCount)
    {
        pFirst[nHole] = pFirst[nChild - 1];
        nHole = nChild - 1;
    }
    PromoteHeap(pFirst, nTop, nHole, tValue, tLess);
}
template<class T, class L> inline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            T tValue(pFirst[nHole]);
            sub_0000000140541090(pFirst, nHole, nCount, tValue, tLess);
            if (nHole == 0)
                break;
        }
    }
}
template<class T, class L> inline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(*pLast);
        *pLast = *pFirst;
        AdjustHeap(pFirst, 0LL, pLast - pFirst, 0LL, tValue, tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x000000014053F1A0
void sub_000000014053F1A0(Entry_14053E5D0* pFirst, Entry_14053E5D0* pLast, Less tLess)
{
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
