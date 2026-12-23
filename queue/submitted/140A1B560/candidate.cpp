typedef void* Item;
struct Less
{
    void* pOwner;                           // 0x00
    void* pContext;                         // 0x08

    bool sub_0000000140A1A2F0(void* pLeft, void* pRight) const;   // 0x0000000140A1A2F0
    bool operator()(const Item& pLeft, const Item& pRight) const { return sub_0000000140A1A2F0(pLeft, pRight); }
};
Item* sub_0000000140A1C270(Item* pFirst, Item* pLast, Less tLess);   // 0x0000000140A1C270
void sub_0000000140A1C4D0(Item* pFirst, Item* pLast, Less tLess);   // 0x0000000140A1C4D0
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
// 0x0000000140A1B560
void sub_0000000140A1B560(Item* pFirst, Item* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Item* const pPivot = pLast - 1;
        Item* pLeft = pFirst;
        Item* pRight = pPivot;
        Item* pLeftEqual = pFirst;
        Item* pRightEqual = pPivot;
        Swap(*sub_0000000140A1C270(pFirst, pLast, tLess), *pPivot);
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
                Swap(*pLeftEqual++, *pLeft);
            if (!tLess(*pPivot, *pRight) && !tLess(*pRight, *pPivot))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, *pPivot);
        Item* pBack = pLeft - 1;
        ++pLeft;
        for (Item* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140A1B560(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140A1C4D0(pFirst, pLast, tLess);
    else
        {
        if (pLast > pFirst)
            InsertionSort(pFirst, pLast, tLess);
    }
}
