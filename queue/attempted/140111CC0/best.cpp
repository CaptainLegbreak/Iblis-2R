#include <new>
typedef void* Item;
struct Less
{
    struct Extra
    {
        int nFirst;                         // 0x00
        int nSecond;                        // 0x04
        void* p08;                          // 0x08
    };

    int (*pfnLess)(void* pLeft, void* pRight, int nSecond, int nFirst);   // 0x00
    Extra tExtra;                           // 0x08

    Less(const Less& o) : pfnLess(o.pfnLess), tExtra(o.tExtra) {}

    bool operator()(const Item& pLeft, const Item& pRight) const
    {
        int (*const pfn)(void*, void*, int, int) = pfnLess;
        const int nFirst = tExtra.nFirst;
        const int nSecond = tExtra.nSecond;
        return pfn(pLeft, pRight, nSecond, nFirst) != 0;
    }
};
void** sub_00000001401121C0(void** p1, void** p2, void** p3, Less* pLess);   // 0x00000001401121C0
void sub_0000000140112270(void** pFirst, long long nHole, long long nBottom, void*& rValue, Less* pLess);   // 0x0000000140112270
// Not original: one place on the stack for every copy of the comparison that a call gets, as the game's build shares it.
union Slot
{
    Less tCopy;

    Slot() {}
    ~Slot() {}
    Less* Copy(const Less& tLess) { return new (&tCopy) Less(tLess); }
};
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

template<class T, class L> inline T* Ninther(T* pFirst, T* pMiddle, T* pLast, L tLess, Slot& tSlot)
{
    const long long nStep = (pLast - pFirst + 1) / 8;
    T* const p1 = sub_00000001401121C0(pFirst, pFirst + nStep, pFirst + 2 * nStep, tSlot.Copy(tLess));
    T* const p2 = sub_00000001401121C0(pMiddle - nStep, pMiddle, pMiddle + nStep, tSlot.Copy(tLess));
    T* const p3 = sub_00000001401121C0(pLast - 2 * nStep, pLast - nStep, pLast, tSlot.Copy(tLess));
    return sub_00000001401121C0(p1, p2, p3, tSlot.Copy(tLess));
}
template<class T, class L> inline T* FindPivot(T* pFirst, T* pLast, L tLess, Slot& tSlot)
{
    T* const pMiddle = pFirst + (pLast - pFirst) / 2;
    --pLast;
    return Ninther(pFirst, pMiddle, pLast, tLess, tSlot);
}
template<class T, class L> inline void MakeHeap(T* pFirst, T* pLast, L tLess, Slot& tSlot)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;; --nHole)
        {
            T tValue(pFirst[nHole]);
            sub_0000000140112270(pFirst, nHole, nCount, tValue, tSlot.Copy(tLess));
            if (nHole == 0)
                break;
        }
    }
}
template<class T, class L> inline void HeapSort(T* pFirst, T* pLast, L tLess, Slot& tSlot)
{
    MakeHeap(pFirst, pLast, tLess, tSlot);
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(*pLast);
        *pLast = *pFirst;
        sub_0000000140112270(pFirst, 0, pLast - pFirst, tValue, tSlot.Copy(tLess));
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140111CC0
void sub_0000000140111CC0(Item* pFirst, Item* pLast, long long nDepth, Less& tLess)
{
    Slot tSlot;
    while (pLast - pFirst > 32 && nDepth > 0)
    {
        Item* const pPivot = pLast - 1;
        Item* pLeft = pFirst;
        Item* pRight = pPivot;
        Item* pLeftEqual = pFirst;
        Item* pRightEqual = pPivot;
        Swap(*FindPivot(pFirst, pLast, tLess, tSlot), *pPivot);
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
        Item* pBack = pLeft - 1;
        ++pLeft;
        for (Item* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140111CC0(pFirst, pBack + 1, nDepth, *tSlot.Copy(tLess));
        pFirst = pLeft;
    }
    if (pLast - pFirst > 32)
        HeapSort(pFirst, pLast, tLess, tSlot);
    else
        {
        if (pLast > pFirst)
            InsertionSort(pFirst, pLast, tLess);
    }
}
