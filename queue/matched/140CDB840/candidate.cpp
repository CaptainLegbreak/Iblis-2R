struct Entry_140CDBC90
{
    float fKey;                             // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct Greater
{
    bool operator()(const Entry_140CDBC90& tLeft, const Entry_140CDBC90& tRight) const { return tLeft.fKey < tRight.fKey; }
};
Entry_140CDBC90* sub_0000000140CDBB20(Entry_140CDBC90* pFirst, Entry_140CDBC90* pLast, Greater tLess);   // 0x0000000140CDBB20
// iblis: differs the same object under the type this unit uses
void sub_0000000140CDBC90(Entry_140CDBC90* pFirst, Entry_140CDBC90* pLast, Greater tLess);   // 0x0000000140CDBC90
// iblis: differs the same object under the type this unit uses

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
// 0x0000000140CDB840
void sub_0000000140CDB840(Entry_140CDBC90* pFirst, Entry_140CDBC90* pLast, long long nDepth, Greater tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_140CDBC90* const pPivot = pLast - 1;
        Entry_140CDBC90* pLeft = pFirst;
        Entry_140CDBC90* pRight = pPivot;
        Entry_140CDBC90* pLeftEqual = pFirst;
        Entry_140CDBC90* pRightEqual = pPivot;
        Swap(*sub_0000000140CDBB20(pFirst, pLast, tLess), *pPivot);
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
        Entry_140CDBC90* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_140CDBC90* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_140CDBC90* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140CDB840(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140CDBC90(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
