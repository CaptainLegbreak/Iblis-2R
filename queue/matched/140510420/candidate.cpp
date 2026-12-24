// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140510420
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140510420
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140510420* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140510420* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_140510420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Item_140510420
{
    void* pObject;                          // 0x00
    Count_140510420* pCount;                        // 0x08

    __forceinline Item_140510420() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Item_140510420(Item_140510420&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline void Swap(Item_140510420& t) { void* const a = pObject; pObject = t.pObject; t.pObject = a; Count_140510420* const b = pCount; pCount = t.pCount; t.pCount = b; }
    __forceinline Item_140510420& operator=(Item_140510420&& t) { Item_140510420(static_cast<Item_140510420&&>(t)).Swap(*this); return *this; }
    __forceinline ~Item_140510420()
    {
        Count_140510420* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
                p->DeleteThis();
        }
    }
};
void sub_00000001404D9940(Item_140510420* pFirst, Item_140510420* pLast);   // 0x00000001404D9940
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140510420
{
    Item_140510420* pFirst;                           // 0x00
    Item_140510420* pAssign;                          // 0x08
    Item_140510420* pLast;                            // 0x10
};

struct Vector_140510420
{
    Item_140510420* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140510420* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140510420*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140510420**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140510420* CopyRange(Item_140510420* p, Item_140510420* pEnd, Item_140510420* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140510420(static_cast<Item_140510420&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140510420* pFirst, Item_140510420* pLast, Item_140510420* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140510420&&>(*--pLast);
    }
    Gap_140510420 InsertGap(Item_140510420* pWhere, unsigned long long nCount);
};

// 0x0000000140510420
Gap_140510420 Vector_140510420::InsertGap(Item_140510420* pWhere, unsigned long long nCount)
{
    Gap_140510420 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            CopyRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        const unsigned long long nGrown = nCapacity + nCapacity / 2;
        const unsigned long long& nMax = nGrown >= nNew ? nGrown : nNew;
        nNew = nMax;
        nCapacity = nNew;
        Item_140510420* const pNew = static_cast<Item_140510420*>(Allocate(nNew * sizeof(Item_140510420), 16));
        Item_140510420* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140510420* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001404D9940(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
