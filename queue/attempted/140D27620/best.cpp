struct Vtbl_14179CDF8;
struct Range
{
    unsigned char bFlag;                    // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18

    Range(const Range& t) : bFlag(t.bFlag), pUnk08(t.pUnk08), pUnk10(t.pUnk10), pUnk18(t.pUnk18) {}
    Range& operator=(const Range& t)
    {
        bFlag = t.bFlag;
        pUnk08 = t.pUnk08;
        pUnk10 = t.pUnk10;
        pUnk18 = t.pUnk18;
        return *this;
    }
};
// A record with virtual functions: a copy keeps its own table.
struct Entry_140D27620
{
    virtual void Slot0();
    Range tUnk08;                           // 0x08
    Range tUnk28;                           // 0x28
    unsigned char bUnk48;                   // 0x48
    int nUnk4C;                             // 0x4C
    unsigned char bUnk50;                   // 0x50
};
struct Delegate
{
    void* pUnk00;                           // 0x00
    void* pObject;                          // 0x08
};
struct Less
{
    bool (*pfnLess)(void* pObject, const Entry_140D27620& tLeft, const Entry_140D27620& tRight);   // 0x00
    Delegate tDelegate;                     // 0x08

    void Set(const Less& t)
    {
        pfnLess = t.pfnLess;
        tDelegate = t.tDelegate;
    }

    bool operator()(const Entry_140D27620& tLeft, const Entry_140D27620& tRight) const 
    {
        bool (*const pfn)(void*, const Entry_140D27620&, const Entry_140D27620&) = pfnLess;
        return pfn(tDelegate.pObject, tLeft, tRight);
    }
};
void sub_0000000140D27530(Entry_140D27620* pLeft, Entry_140D27620* pRight);   // 0x0000000140D27530
inline void Swap(Entry_140D27620& tLeft, Entry_140D27620& tRight) { sub_0000000140D27530(&tLeft, &tRight); }
Entry_140D27620* sub_0000000140D28080(Entry_140D27620* p1, Entry_140D27620* p2, Entry_140D27620* p3, const Less& tLess);   // 0x0000000140D28080
inline Entry_140D27620* Median3(Entry_140D27620* p1, Entry_140D27620* p2, Entry_140D27620* p3, const Less& tLess) { Less tCopy; tCopy.pfnLess = tLess.pfnLess; tCopy.tDelegate = tLess.tDelegate; return sub_0000000140D28080(p1, p2, p3, tCopy); }
void sub_0000000140D27B50(Entry_140D27620* pFirst, Entry_140D27620* pLast, const Less& tLess);
inline void HeapSort(Entry_140D27620* pFirst, Entry_140D27620* pLast, const Less& tLess) { Less tCopy; tCopy.pfnLess = tLess.pfnLess; tCopy.tDelegate = tLess.tDelegate; sub_0000000140D27B50(pFirst, pLast, tCopy); }   // 0x0000000140D27B50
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
template<class T, class L> inline void InsertionSort(T* pFirst, T* pLast, const L& tLessThan)
{
    if (pLast > pFirst)
    {
        L tLess;
        tLess.pfnLess = tLessThan.pfnLess;
        tLess.tDelegate = tLessThan.tDelegate;
        for (T* pNext = pFirst + 1; pNext != pLast; ++pNext)
        {
            T* pHole = pNext;
            T tValue(static_cast<T&&>(*pNext));
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = static_cast<T&&>(pHole[-1]);
                --pHole;
            }
            *pHole = static_cast<T&&>(tValue);
        }
    }
}

template<class T, class L> inline T* Ninther(T* pFirst, T* pMiddle, T* pLast, const L& tLess)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    // non-original: the four calls share one copy of the comparison, set again for each, as the original's stack slot shows.
    L tCopy;
    tCopy.Set(tLess);
    T* const p1 = sub_0000000140D28080(pFirst, pFirst + nStep, pFirst + 2 * nStep, tCopy);
    tCopy.Set(tLess);
    T* const p2 = sub_0000000140D28080(pMiddle - nStep, pMiddle, pMiddle + nStep, tCopy);
    tCopy.Set(tLess);
    T* const p3 = sub_0000000140D28080(pLast - 2 * nStep, pLast - nStep, pLast, tCopy);
    tCopy.Set(tLess);
    return sub_0000000140D28080(p1, p2, p3, tCopy);
}
template<class T, class L> inline T* FindPivot(T* pFirst, T* pLast, const L& tLessThan)
{
    L tLess;
    tLess.pfnLess = tLessThan.pfnLess;
    tLess.tDelegate = tLessThan.tDelegate;
    T* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess);
}

void sub_0000000140D27620(Entry_140D27620* pFirst, Entry_140D27620* pLast, long long nDepth, const Less& tLess);   // 0x0000000140D27620
inline void Sort(Entry_140D27620* pFirst, Entry_140D27620* pLast, long long nDepth, const Less& tLess) { Less tCopy; tCopy.pfnLess = tLess.pfnLess; tCopy.tDelegate = tLess.tDelegate; sub_0000000140D27620(pFirst, pLast, nDepth, tCopy); }

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140D27620
void sub_0000000140D27620(Entry_140D27620* pFirst, Entry_140D27620* pLast, long long nDepth, const Less& tLess)
{
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_140D27620* const pPivot = pLast - 1;
        Entry_140D27620* pLeft = pFirst;
        Entry_140D27620* pRight = pPivot;
        Entry_140D27620* pLeftEqual = pFirst;
        Entry_140D27620* pRightEqual = pPivot;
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
        Entry_140D27620* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_140D27620* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_140D27620* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        Sort(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
