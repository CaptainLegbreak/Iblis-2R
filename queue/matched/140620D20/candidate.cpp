// iblis: std:c++17
// The heap step of std::sort over owning pointers, ordered by the objects' priority at +0x88.
#include <utility>

struct Pool_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_140621960
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x80];
    int nPriority;                          // 0x88
};

// An owning pointer: destroys the object in place and gives its memory back to the allocator.
struct Item_140621960
{
    Object_140621960* pObject;              // 0x00

    __forceinline Item_140621960(Item_140621960&& t) : pObject(t.Release()) {}
    __forceinline Object_140621960* Release() { Object_140621960* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140621960* pNew)
    {
        Object_140621960* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140620560*>((Pool_140620560**)((char*)&g_0000000141998D18))->Free(pOld);
        }
    }
    __forceinline ~Item_140621960()
    {
        // non-original: held in a one-member struct, which gives the original's register choice
        struct Holder { Object_140621960* p; };
        Holder tOld;
        tOld.p = pObject;
        if (tOld.p)
        {
            tOld.p->Destroy(0);
            reinterpret_cast<Pool_140620560*>((Pool_140620560**)((char*)&g_0000000141998D18))->Free(tOld.p);
        }
    }
    __forceinline Item_140621960& operator=(Item_140621960&& t) { Reset(t.Release()); return *this; }
};

struct Less
{
    bool operator()(const Item_140621960& a, const Item_140621960& b) const { return a.pObject->nPriority < b.pObject->nPriority; }
};

// The heap helpers as the older standard library this code was built with wrote them: the hole walks down while its
// first child index is below the bottom.
inline void Swap(Item_140621960& tLeft, Item_140621960& tRight)
{
    Object_140621960* const p = tLeft.pObject;
    tLeft.pObject = tRight.pObject;
    tRight.pObject = p;
}
Item_140621960* sub_0000000140621130(Item_140621960* pFirst, Item_140621960* pLast, Less tLess);   // 0x0000000140621130
void sub_0000000140621960(Item_140621960* pFirst, long long nHole, long long nBottom, Item_140621960&& tValue, Less tLess);   // 0x0000000140621960
inline void AdjustHeap(Item_140621960* pFirst, long long nHole, long long nCount, Item_140621960& tValue, Less tLess) { sub_0000000140621960(pFirst, nHole, nCount, static_cast<Item_140621960&&>(tValue), tLess); }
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
            T tValue = static_cast<T&&>(*pNext);
            T* pHole = pNext;
            while (pHole != pFirst && tLess(tValue, pHole[-1]))
            {
                *pHole = static_cast<T&&>(pHole[-1]);
                --pHole;
            }
            *pHole = static_cast<T&&>(tValue);
        }
    }
}

template<class T, class L> inline void HeapSort(T* pFirst, T* pLast, L tLess)
{
    const long long nCount = pLast - pFirst;
    if (nCount >= 2)
    {
        for (long long nHole = (nCount >> 1) - 1;;)
        {
            T tValue(static_cast<T&&>(pFirst[nHole]));
            AdjustHeap(pFirst, nHole, nCount, tValue, tLess);
            if (nHole-- == 0)
                break;
        }
    }
    while (pLast - pFirst > 1)
    {
        --pLast;
        T tValue(static_cast<T&&>(*pLast));
        *pLast = static_cast<T&&>(*pFirst);
        AdjustHeap(pFirst, 0, pLast - pFirst, tValue, tLess);
    }
}

// Sorts by the key: a quicksort that keeps what equals the pivot at both ends until the halves are done, a heap sort when it
// goes too deep, and an insertion sort for 32 entries or fewer.
// 0x0000000140620D20
void sub_0000000140620D20(Item_140621960* pFirst, Item_140621960* pLast, long long nDepth, Less tLess)
{
    // Not original: the end passes through the variable that later walks back from the pivot, which settles the registers.
    Item_140621960* pBack = pLast;
    Item_140621960* const pEnd = pBack;
    while (pEnd - pFirst > 32 && nDepth > 0)
    {
        Item_140621960* const pPivot = pEnd - 1;
        Item_140621960* pLeft = pFirst;
        Item_140621960* pRight = pPivot;
        Item_140621960* pLeftEqual = pFirst;
        Item_140621960* pRightEqual = pPivot;
        Swap(*sub_0000000140621130(pFirst, pEnd, tLess), *pPivot);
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
        pBack = pLeft - 1;
        ++pLeft;
        for (Item_140621960* p = pFirst; p + 1 < pLeftEqual; ++p, --pBack)
            Swap(*p, *pBack);
        for (Item_140621960* p = pPivot - 1; p > pRightEqual; --p, ++pLeft)
            Swap(*pLeft, *p);
        nDepth >>= 1;
        sub_0000000140620D20(pFirst, pBack + 1, nDepth, tLess);
        pFirst = pLeft;
    }
    if (pEnd - pFirst > 32)
        HeapSort(pFirst, pEnd, tLess);
    else
        InsertionSort(pFirst, pEnd, tLess);
}
