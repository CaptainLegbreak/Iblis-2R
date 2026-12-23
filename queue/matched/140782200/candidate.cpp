struct Value
{
    long long nValue;
};
bool sub_00000001407814B0(const long long& nLeft, const long long& nRight);   // 0x00000001407814B0
struct Less
{
    // The function to compare with. It is always the one below: link-time code generation calls that one directly.
    bool (*pfnLess)(const long long& nLeft, const long long& nRight);   // 0x00

    bool operator()(const Value& tLeft, const Value& tRight) const { return sub_00000001407814B0(tLeft.nValue, tRight.nValue); }
};
template<class T, class L> inline void PromoteHeap(T* pFirst, long long nTop, long long nHole, const T& tValue, L tLess)
{
    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && tLess(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
template<class T, class L> inline void AdjustHeap(T* pFirst, long long nTop, long long nHole, long long nCount, const T& tValue, L tLess)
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
            AdjustHeap(pFirst, nHole, nHole, nCount, tValue, tLess);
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
        AdjustHeap(pFirst, 0LL, 0LL, pLast - pFirst, tValue, tLess);
    }
}

// Sorts with a heap: the whole range is made one, then its largest entry goes to the end each time.
// 0x0000000140782200
void sub_0000000140782200(Value* pFirst, Value* pLast, Less tLess)
{
    // Not original: a copy whose member is read and dropped. The game's build stores the function's address in its stack slot and
    // never reads it, because link-time code generation put the one function there is in place of every use.
    Less tKeep = tLess;
    Less* const pKeep = &tKeep;
    (void)pKeep->pfnLess;
    MakeHeap(pFirst, pLast, tLess);
    SortHeap(pFirst, pLast, tLess);
}
