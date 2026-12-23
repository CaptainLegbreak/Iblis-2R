struct Entry_140105D10
{
    short nLow;                             // 0x00
    short nKey;                             // 0x02
    int nValue;                             // 0x04
};
struct Less
{
    bool operator()(const Entry_140105D10& tLeft, const Entry_140105D10& tRight) const { return tLeft.nKey < tRight.nKey; }
};
Entry_140105D10* sub_0000000140105BA0(Entry_140105D10* pFirst, Entry_140105D10* pLast, Less tLess);   // 0x0000000140105BA0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_0000000140105D10(Entry_140105D10* pFirst, Entry_140105D10* pLast, Less tLess);   // 0x0000000140105D10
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
// 0x0000000140105920
void sub_0000000140105920(Entry_140105D10* pFirst, Entry_140105D10* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_140105D10* const pPivot = pLast - 1;
        Entry_140105D10* pLeft = pFirst;
        Entry_140105D10* pRight = pPivot;
        Entry_140105D10* pLeftEqual = pFirst;
        Entry_140105D10* pRightEqual = pPivot;
        Swap(*sub_0000000140105BA0(pFirst, pLast, tLess), *pPivot);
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
        Entry_140105D10* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_140105D10* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_140105D10* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140105920(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140105D10(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
