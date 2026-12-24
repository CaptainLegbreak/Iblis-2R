struct Payload_140857DC0
{
    int aWords[4];
};
struct Item_140857DC0
{
    int nKey;                               // 0x00
    Payload_140857DC0 tPayload;             // 0x04

    Item_140857DC0(const Item_140857DC0&) = default;
    Item_140857DC0& operator=(const Item_140857DC0& t) { nKey = t.nKey; tPayload = t.tPayload; return *this; }
};
struct Less
{
    bool operator()(const Item_140857DC0& tLeft, const Item_140857DC0& tRight) const { return tLeft.nKey < tRight.nKey; }
};
Item_140857DC0* sub_0000000140853DD0(Item_140857DC0* pFirst, Item_140857DC0* pLast, Less tLess);   // 0x0000000140853DD0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_0000000140853F50(Item_140857DC0* pFirst, Item_140857DC0* pLast, Less tLess);   // 0x0000000140853F50
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read

template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
// The entries are swapped member by member, as std::pair does.
inline void Swap(Item_140857DC0& tLeft, Item_140857DC0& tRight)
{
    Swap(tLeft.nKey, tRight.nKey);
    Swap(tLeft.tPayload, tRight.tPayload);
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
// 0x00000001408522D0
void sub_00000001408522D0(Item_140857DC0* pFirst, Item_140857DC0* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Item_140857DC0* const pPivot = pLast - 1;
        Item_140857DC0* pLeft = pFirst;
        Item_140857DC0* pRight = pPivot;
        Item_140857DC0* pLeftEqual = pFirst;
        Item_140857DC0* pRightEqual = pPivot;
        Swap(*sub_0000000140853DD0(pFirst, pLast, tLess), *pPivot);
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
        Item_140857DC0* pBack = pLeft - 1;
        ++pLeft;
        for (Item_140857DC0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item_140857DC0* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408522D0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_0000000140853F50(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
