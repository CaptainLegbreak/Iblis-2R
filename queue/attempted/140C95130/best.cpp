struct sub_0000000140C94720_Inner;
struct sub_0000000140C94720_Item { void* pVTable; sub_0000000140C94720_Inner* pInner; };
bool sub_0000000140C94720(sub_0000000140C94720_Item* pFirst, sub_0000000140C94720_Item* pSecond);   // 0x0000000140C94720
struct Pointer
{
    void* p;
};
struct Item_140C956A0
{
    Pointer pVTable;                        // 0x00
    Pointer pInner;                         // 0x08

    Item_140C956A0(const Item_140C956A0& o) { pVTable.p = o.pVTable.p; pInner.p = o.pInner.p; }
    Item_140C956A0& operator=(const Item_140C956A0& o) { pVTable.p = o.pVTable.p; pInner.p = o.pInner.p; return *this; }
};
struct Less
{
    // The function to compare with. It is always the one below: link-time code generation calls that one directly.
    bool (*pfnLess)(sub_0000000140C94720_Item* pFirst, sub_0000000140C94720_Item* pSecond);   // 0x00

    bool operator()(const Item_140C956A0& tLeft, const Item_140C956A0& tRight) const { return sub_0000000140C94720((sub_0000000140C94720_Item*)&tLeft, (sub_0000000140C94720_Item*)&tRight); }
};
Item_140C956A0* sub_0000000140C955F0(Item_140C956A0* p1, Item_140C956A0* p2, Item_140C956A0* p3);   // 0x0000000140C955F0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline Item_140C956A0* Median3(Item_140C956A0* p1, Item_140C956A0* p2, Item_140C956A0* p3, Less tLess) { return sub_0000000140C955F0(p1, p2, p3); }
void sub_0000000140C956A0(Item_140C956A0* pFirst, long long nHole, long long nCount, Item_140C956A0& tValue);   // 0x0000000140C956A0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline void AdjustHeap(Item_140C956A0* pFirst, long long nHole, long long nCount, Item_140C956A0& tValue, Less tLess) { sub_0000000140C956A0(pFirst, nHole, nCount, tValue); }
template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
// The entries are swapped member by member, as std::pair does.
inline void Swap(Item_140C956A0& tLeft, Item_140C956A0& tRight)
{
    Swap(tLeft.pVTable, tRight.pVTable);
    Swap(tLeft.pInner, tRight.pInner);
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

template<class T, class L> inline T* Ninther(T* pFirst, T* pMiddle, T* pLast, L tLess)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    T* const p1 = Median3(pFirst, pFirst + nStep, pFirst + 2 * nStep, tLess);
    T* const p2 = Median3(pMiddle - nStep, pMiddle, pMiddle + nStep, tLess);
    T* const p3 = Median3(pLast - 2 * nStep, pLast - nStep, pLast, tLess);
    return Median3(p1, p2, p3, tLess);
}
template<class T, class L> inline T* FindPivot(T* pFirst, T* pLast, L tLess)
{
    T* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess);
}
template<class T, class L> inline void HeapSort(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            T tValue(pFirst[nHole]);
            AdjustHeap(pFirst, nHole, nCount, tValue, tLess);
            if (nHole == 0)
                break;
        }
    }
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(*pLast);
        *pLast = *pFirst;
        AdjustHeap(pFirst, 0, pLast - pFirst, tValue, tLess);
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140C95130
void sub_0000000140C95130(Item_140C956A0* pFirst, Item_140C956A0* pLast, long long nDepth, Less tLess)
{
    // Not original: a copy whose member is read and dropped. The game's build stores the function's address in its stack slot and
    // never reads it, because link-time code generation put the one function there is in place of every use.
    Less tKeep = tLess;
    Less* const pKeep = &tKeep;
    (void)pKeep->pfnLess;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Item_140C956A0* const pPivot = pLast - 1;
        Item_140C956A0* pLeft = pFirst;
        Item_140C956A0* pRight = pPivot;
        Item_140C956A0* pLeftEqual = pFirst;
        Item_140C956A0* pRightEqual = pPivot;
        Swap(*FindPivot(pFirst, pLast, tLess), *pPivot);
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
        Item_140C956A0* pBack = pLeft - 1;
        ++pLeft;
        for (Item_140C956A0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item_140C956A0* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140C95130(pFirst, pBack + 1, nDepth, { sub_0000000140C94720 });
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
