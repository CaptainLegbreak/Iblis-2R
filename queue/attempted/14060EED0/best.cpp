// iblis: std:c++17
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct RefCount_140097000
{
    virtual void Unused00();
    virtual void Unused08();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
// A weak pointer: it keeps the counts alive, not the object.
struct WeakPtr
{
    void* pObject;                          // 0x00
    RefCount_140097000* pRep;               // 0x08

    WeakPtr(WeakPtr&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep) { tOther.pRep = nullptr; }
    // The original has no test for a moved-from pointer at the end of its scope, so this type has no destructor here.
    void Take(const WeakPtr& tOther)
    {
        RefCount_140097000* const pOld = pRep;
        pObject = tOther.pObject;
        pRep = tOther.pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
    WeakPtr& operator=(WeakPtr&& tOther)
    {
        RefCount_140097000* const pOld = pRep;
        void* const pNewObject = tOther.pObject;
        RefCount_140097000* const pNewRep = tOther.pRep;
        tOther.pRep = nullptr;
        pObject = pNewObject;
        pRep = pNewRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
        return *this;
    }
};
struct Vector3
{
    float x, y, z;
};
struct Entry_14060EED0
{
    WeakPtr tObject;                        // 0x00
    long long nUnk10;                       // 0x10
    long long nUnk18;                       // 0x18
    Vector3 tUnk20;                         // 0x20
    unsigned char bUnk2C;                   // 0x2C

    Entry_14060EED0(Entry_14060EED0&&) = default;
    Entry_14060EED0& operator=(Entry_14060EED0&&) = default;
    // Takes over a value that is never used again: what it held isn't cleared.
    void Take(const Entry_14060EED0& tOther)
    {
        tObject.Take(tOther.tObject);
        nUnk10 = tOther.nUnk10;
        nUnk18 = tOther.nUnk18;
        tUnk20 = tOther.tUnk20;
        bUnk2C = tOther.bUnk2C;
    }
};
void sub_000000014060F380(Entry_14060EED0* pLeft, Entry_14060EED0* pRight);   // 0x000000014060F380
inline void Swap(Entry_14060EED0& tLeft, Entry_14060EED0& tRight) { sub_000000014060F380(&tLeft, &tRight); }
struct Less
{
    void* pContext;                         // 0x00

    Less(void* p) : pContext(p) {}
    bool sub_000000014060C280(const Entry_14060EED0& tLeft, const Entry_14060EED0& tRight) const;   // 0x000000014060C280
    bool operator()(const Entry_14060EED0& tLeft, const Entry_14060EED0& tRight) const { return sub_000000014060C280(tLeft, tRight); }
};
Entry_14060EED0* sub_000000014060F770(Entry_14060EED0* p1, Entry_14060EED0* p2, Entry_14060EED0* p3, Less tLess);   // 0x000000014060F770
inline Entry_14060EED0* Median3(Entry_14060EED0* p1, Entry_14060EED0* p2, Entry_14060EED0* p3, Less tLess) { return sub_000000014060F770(p1, p2, p3, tLess); }
void sub_000000014060F4A0(Entry_14060EED0* pFirst, Entry_14060EED0* pLast, Less tLess);   // 0x000000014060F4A0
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
            T* pHole = pNext;
            T tValue(static_cast<T&&>(*pNext));
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = static_cast<T&&>(pHole[-1]);
                --pHole;
            }
            pHole->Take(tValue);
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

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x000000014060EED0
void sub_000000014060EED0(Entry_14060EED0* pFirst, Entry_14060EED0* pSlot, long long nDepth, Less tLess)
{
    // non-original: the end parameter is used again, by reference, as the left position, which gives the original's stack slots.
    Entry_14060EED0* const pLast = pSlot;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Entry_14060EED0* const pPivot = pLast - 1;
        Entry_14060EED0*& pLeft = pSlot;
        pLeft = pFirst;
        Entry_14060EED0* pRight = pPivot;
        Entry_14060EED0* pLeftEqual = pFirst;
        Entry_14060EED0* pRightEqual = pPivot;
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
        Entry_14060EED0* pBack = pLeft - 1;
        ++pLeft;
        for (Entry_14060EED0* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Entry_14060EED0* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_000000014060EED0(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        sub_000000014060F4A0(pFirst, pLast, tLess);
    else
        InsertionSort(pFirst, pLast, tLess);
}
