struct Entry_14024FEA0
{
    short nId;                              // 0x00
    int nKey;                               // 0x04

    Entry_14024FEA0(const Entry_14024FEA0&) = default;
    Entry_14024FEA0& operator=(const Entry_14024FEA0& tOther)
    {
        nId = tOther.nId;
        nKey = tOther.nKey;
        return *this;
    }
};
struct Less
{
    bool operator()(const Entry_14024FEA0& tLeft, const Entry_14024FEA0& tRight) const { return tLeft.nKey > tRight.nKey; }
};
Entry_14024FEA0* sub_000000014024FD50(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, Less tLess);   // 0x000000014024FD50
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_000000014024FEA0(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, Less tLess);   // 0x000000014024FEA0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read

template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
// The entries are swapped member by member, as std::pair does.
inline void Swap(Entry_14024FEA0& tLeft, Entry_14024FEA0& tRight)
{
    Swap(tLeft.nId, tRight.nId);
    Swap(tLeft.nKey, tRight.nKey);
}
template<class T> inline T* Next(T*& p)
{
    T* const pOld = p;
    ++p;
    return pOld;
}
template<class T, class L> inline void InsertionSort(T* pFirst, T* pLast, L tLess)
{
    if (pLast > pFirst)
    {
        for (T* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            const T tValue = *pNext;
            T* pHole = pNext;
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = pHole[-1];
                --pHole;
            }
            *pHole = tValue;
        }
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x000000014024FA80
void sub_000000014024FA80(Entry_14024FEA0* pFirst, Entry_14024FEA0* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_14024FEA0* const pPivot = pLast - 1;
        Entry_14024FEA0* pLeft = pFirst;
        Entry_14024FEA0* pRight = pPivot;
        Entry_14024FEA0* pLeftEqual = pFirst;
        Entry_14024FEA0* pRightEqual = pPivot;
        Swap(*sub_000000014024FD50(pFirst, pLast, tLess), *pPivot);
        for (;;)
        {
            while (tLess(*pLeft, *pPivot))
                ++pLeft;
            do
            {
                --pRight;
            } while (tLess(*pPivot, *pRight) && pRight != pFirst);
            if (pLeft >= pRight)
                break;
            Swap(*pLeft, *pRight);
            if (!tLess(*pLeft, *pPivot) && !tLess(*pPivot, *pLeft))
                Swap(*Next(pLeftEqual), *pLeft);
            if (!tLess(*pPivot, *pRight) && !tLess(*pRight, *pPivot))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, *pPivot);
        Entry_14024FEA0* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_14024FEA0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_14024FEA0* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_000000014024FA80(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_000000014024FEA0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
