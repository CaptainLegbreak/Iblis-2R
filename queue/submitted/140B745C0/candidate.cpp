struct Entry_140B74950
{
    unsigned long long nKey;                // 0x00
    unsigned long long nValue;              // 0x08
};
struct Less
{
    bool operator()(const Entry_140B74950& tLeft, const Entry_140B74950& tRight) const { return tLeft.nKey < tRight.nKey; }
};
Entry_140B74950* sub_0000000140B74800(Entry_140B74950* pFirst, Entry_140B74950* pLast, Less tLess);   // 0x0000000140B74800
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_0000000140B74950(Entry_140B74950* pFirst, Entry_140B74950* pLast, Less tLess);   // 0x0000000140B74950
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read

template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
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
// 0x0000000140B745C0
void sub_0000000140B745C0(Entry_140B74950* pFirst, Entry_140B74950* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_140B74950* const pPivot = pLast - 1;
        Entry_140B74950* pLeft = pFirst;
        Entry_140B74950* pRight = pPivot;
        Entry_140B74950* pLeftEqual = pFirst;
        Entry_140B74950* pRightEqual = pPivot;
        Swap(*sub_0000000140B74800(pFirst, pLast, tLess), *pPivot);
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
        Entry_140B74950* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_140B74950* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_140B74950* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140B745C0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140B74950(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
