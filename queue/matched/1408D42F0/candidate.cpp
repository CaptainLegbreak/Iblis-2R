struct Item_1408D4890
{
    unsigned int nKey;                      // 0x00
};
typedef Item_1408D4890* ItemPtr;
struct Less
{
    bool operator()(const ItemPtr& tLeft, const ItemPtr& tRight) const { return tLeft->nKey < tRight->nKey; }
};
ItemPtr* sub_00000001408D4530(ItemPtr* pFirst, ItemPtr* pLast, Less tLess);   // 0x00000001408D4530
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_00000001408D4890(ItemPtr* pFirst, ItemPtr* pLast, Less tLess);   // 0x00000001408D4890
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
// 0x00000001408D42F0
void sub_00000001408D42F0(ItemPtr* pFirst, ItemPtr* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        ItemPtr* const pPivot = pLast - 1;
        ItemPtr* pLeft = pFirst;
        ItemPtr* pRight = pPivot;
        ItemPtr* pLeftEqual = pFirst;
        ItemPtr* pRightEqual = pPivot;
        Swap(*sub_00000001408D4530(pFirst, pLast, tLess), *pPivot);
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
        ItemPtr* pBack = pLeft - 1;
        ++pLeft;
        for (ItemPtr* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (ItemPtr* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408D42F0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001408D4890(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
