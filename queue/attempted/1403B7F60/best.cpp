struct Object_1403B85C0
{
    char unk0x00[8];                        // 0x00
    unsigned int nId;                       // 0x08
};
struct Entry_1403B85C0
{
    Object_1403B85C0* pObject;              // 0x00
    unsigned int nPriority;                 // 0x08
};
struct Less
{
    bool operator()(const Entry_1403B85C0& tLeft, const Entry_1403B85C0& tRight) const
    {
        if (tLeft.nPriority < tRight.nPriority)
            return true;
        if (tLeft.nPriority > tRight.nPriority)
            return false;
        unsigned int nLeft = 0xFFFFFFFF;
        if (tLeft.pObject)
            nLeft = tLeft.pObject->nId;
        const unsigned int nRight = tRight.pObject == nullptr ? 0xFFFFFFFF : tRight.pObject->nId;
        return nLeft < nRight;
    }
};
Entry_1403B85C0* sub_00000001403B8490(Entry_1403B85C0* p1, Entry_1403B85C0* p2, Entry_1403B85C0* p3);   // 0x00000001403B8490
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline Entry_1403B85C0* Median3(Entry_1403B85C0* p1, Entry_1403B85C0* p2, Entry_1403B85C0* p3, Less tLess) { return sub_00000001403B8490(p1, p2, p3); }
void sub_00000001403B85C0(Entry_1403B85C0* pFirst, long long nHole, long long nCount, Entry_1403B85C0& tValue, Less tLess);   // 0x00000001403B85C0
// iblis: differs its own unit leaves out or renames the comparison object, which is empty and never read
inline void AdjustHeap(Entry_1403B85C0* pFirst, long long nHole, long long nCount, Entry_1403B85C0& tValue, Less tLess) { sub_00000001403B85C0(pFirst, nHole, nCount, tValue, tLess); }

template<class T> inline void Swap(T& tLeft, T& tRight)
{
    const T tOld = tLeft;
    tLeft = tRight;
    tRight = tOld;
}
template<class T, class L> inline bool IsEqual(const T& tLeft, const T& tRight, L tLess)
{
    return !tLess(tLeft, tRight) && !tLess(tRight, tLeft);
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
// 0x00000001403B7F60
void sub_00000001403B7F60(Entry_1403B85C0* pFirst, Entry_1403B85C0* pLast, long long nDepth, Less tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_1403B85C0* pLeft = pFirst;
        Entry_1403B85C0* pRight = pLast - 1;
        Entry_1403B85C0* pLeftEqual = pFirst;
        Entry_1403B85C0* pRightEqual = pLast - 1;
        Swap(*FindPivot(pFirst, pLast, tLess), pLast[-1]);
        for (;;)
        {
            while (tLess(*pLeft, pLast[-1]))
                ++pLeft;
            do
            {
                --pRight;
            } while (tLess(pLast[-1], *pRight) && pRight != pFirst);
            if (pLeft >= pRight)
                break;
            Swap(*pLeft, *pRight);
            if (IsEqual(*pLeft, pLast[-1], tLess))
                Swap(*Next(pLeftEqual), *pLeft);
            if (IsEqual(pLast[-1], *pRight, tLess))
                Swap(*pRight, *--pRightEqual);
            ++pLeft;
        }
        Swap(*pLeft, pLast[-1]);
        Entry_1403B85C0* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_1403B85C0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_1403B85C0* p = pLast - 2; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_00000001403B7F60(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
