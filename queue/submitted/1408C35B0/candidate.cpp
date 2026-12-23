typedef unsigned int Entry_1408C5180;
struct Less
{
    bool operator()(const Entry_1408C5180& tLeft, const Entry_1408C5180& tRight) const { return tLeft < tRight; }
};
Entry_1408C5180* sub_00000001408C5040(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, Less tLess);   // 0x00000001408C5040
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_00000001408C5180(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, Less tLess);   // 0x00000001408C5180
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
// 0x00000001408C35B0
void sub_00000001408C35B0(Entry_1408C5180* pFirst, Entry_1408C5180* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_1408C5180* const pPivot = pLast - 1;
        Entry_1408C5180* pLeft = pFirst;
        Entry_1408C5180* pRight = pPivot;
        Entry_1408C5180* pLeftEqual = pFirst;
        Entry_1408C5180* pRightEqual = pPivot;
        Swap(*sub_00000001408C5040(pFirst, pLast, tLess), *pPivot);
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
        Entry_1408C5180* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_1408C5180* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_1408C5180* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408C35B0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001408C5180(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
