typedef int Index;
struct Predicate { unsigned long long value; };
__declspec(noalias) bool sub_0000000140B67310(const Predicate* pLess, int nLeft, int nRight);   // 0x0000000140B67310
struct Less : Predicate
{
    bool operator()(const Index& nLeft, const Index& nRight) const { return sub_0000000140B67310(this, nLeft, nRight); }
};
template<class T, class L> inline void AdjustHeap(T* pFirst, long long nTop, long long nHole, long long nCount, const T tValue, const L& tLess, const L& tLessUp)
{
    long long nIndex;
    for (nIndex = 2 * nHole + 2; nIndex < nCount; nIndex = 2 * nHole + 2)
    {
        const bool bIsLess = tLess(pFirst[nIndex], pFirst[nIndex - 1]);
        const bool& bLess = bIsLess;
        long long nPick = nIndex - 1;
        if (!bLess)
            nPick = nIndex;
        pFirst[nHole] = pFirst[nPick];
        nHole = nPick;
    }
    if (nIndex == nCount)
    {
        pFirst[nHole] = pFirst[nIndex - 1];
        nHole = nIndex - 1;
    }
    while (nHole > nTop)
    {
        nIndex = (nHole - 1) >> 1;
        const T tParent = pFirst[nIndex];
        if (!tLessUp(tParent, tValue))
            break;
        pFirst[nHole] = tParent;
        nHole = nIndex;
    }
    pFirst[nHole] = tValue;
}
template<class T, class L> inline void MakeHeap(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        L tPick = tLess;
        L tUp = tLess;
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            T tValue(pFirst[nHole]);
            AdjustHeap(pFirst, nHole, nHole, nCount, tValue, tPick, tUp);
            if (nHole == 0)
                break;
        }
    }
}
template<class T, class L> inline void SortHeap(T* pFirst, T* pLast, L tLess)
{
    if (pLast - pFirst > 1)
    {
        L tPick = tLess;
        L tUp = tLess;
        do
        {
            --pLast;
            T tValue(*pLast);
            *pLast = *pFirst;
            AdjustHeap(pFirst, 0LL, 0LL, pLast - pFirst, tValue, tPick, tUp);
        } while (pLast - pFirst > 1);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140B68D30
void sub_0000000140B68D30(Index* pFirst, Index* pLast, Less tLess)
{
    Less& tRef = tLess;
    MakeHeap(pFirst, pLast, tRef);
    SortHeap(pFirst, pLast, tRef);
}
