struct Payload_1408C92C0
{
    int aWords[4];
};
struct Item_1408C92C0
{
    int nKey;                               // 0x00
    Payload_1408C92C0 tPayload;             // 0x04

    Item_1408C92C0(const Item_1408C92C0&) = default;
    Item_1408C92C0& operator=(const Item_1408C92C0& t) { nKey = t.nKey; tPayload = t.tPayload; return *this; }
};
struct Less
{
    bool operator()(const Item_1408C92C0& tLeft, const Item_1408C92C0& tRight) const { return tLeft.nKey < tRight.nKey; }
};
Item_1408C92C0* sub_00000001408C52D0(Item_1408C92C0* pFirst, Item_1408C92C0* pLast, Less tLess);   // 0x00000001408C52D0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
void sub_00000001408C5450(Item_1408C92C0* pFirst, Item_1408C92C0* pLast, Less tLess);   // 0x00000001408C5450
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read

template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
// The entries are swapped member by member, as std::pair does.
inline void Swap(Item_1408C92C0& tLeft, Item_1408C92C0& tRight)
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
// 0x00000001408C37D0
void sub_00000001408C37D0(Item_1408C92C0* pFirst, Item_1408C92C0* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Item_1408C92C0* const pPivot = pLast - 1;
        Item_1408C92C0* pLeft = pFirst;
        Item_1408C92C0* pRight = pPivot;
        Item_1408C92C0* pLeftEqual = pFirst;
        Item_1408C92C0* pRightEqual = pPivot;
        Swap(*sub_00000001408C52D0(pFirst, pLast, tLess), *pPivot);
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
        Item_1408C92C0* pBack = pLeft - 1;
        ++pLeft;
        for (Item_1408C92C0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item_1408C92C0* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001408C37D0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001408C5450(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
