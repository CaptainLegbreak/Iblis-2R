struct Object_1404CFD30
{
    char unk0x000[0x1F8];                   // 0x00
    int nOrder;                             // 0x1F8
};
struct Entry_1404CFD30
{
    Object_1404CFD30* pObject;              // 0x00
    void* pValue;                           // 0x08

    Entry_1404CFD30(const Entry_1404CFD30&) = default;
    Entry_1404CFD30& operator=(const Entry_1404CFD30& t) { pObject = t.pObject; pValue = t.pValue; return *this; }
};
struct Less
{
    bool operator()(Entry_1404CFD30 tLeft, Entry_1404CFD30 tRight) const { return tLeft.pObject->nOrder < tRight.pObject->nOrder; }
};
Entry_1404CFD30* sub_00000001404D06E0(Entry_1404CFD30* pFirst, Entry_1404CFD30* pLast, Less tLess);   // 0x00000001404D06E0
void sub_00000001404D0900(Entry_1404CFD30* pFirst, Entry_1404CFD30* pLast, Less tLess);   // 0x00000001404D0900
template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
// The entries are swapped member by member, as std::pair does.
inline void Swap(Entry_1404CFD30& tLeft, Entry_1404CFD30& tRight)
{
    Swap(tLeft.pObject, tRight.pObject);
    Swap(tLeft.pValue, tRight.pValue);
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
// 0x00000001404CFD30
void sub_00000001404CFD30(Entry_1404CFD30* pFirst, Entry_1404CFD30* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_1404CFD30* const pPivot = pLast - 1;
        Entry_1404CFD30* pLeft = pFirst;
        Entry_1404CFD30* pRight = pPivot;
        Entry_1404CFD30* pLeftEqual = pFirst;
        Entry_1404CFD30* pRightEqual = pPivot;
        Swap(*sub_00000001404D06E0(pFirst, pLast, tLess), *pPivot);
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
        Entry_1404CFD30* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_1404CFD30* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_1404CFD30* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001404CFD30(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_00000001404D0900(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
