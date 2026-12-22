// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_14057EE30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14057EE30
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14057EE30* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14057EE30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_14057EE30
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
struct Item_14057EE30
{
    void* pObject;                          // 0x00
    Count_14057EE30* pCount;                        // 0x08

    __forceinline Item_14057EE30() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Item_14057EE30(Item_14057EE30&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline void Swap(Item_14057EE30& t) { void* const a = pObject; pObject = t.pObject; t.pObject = a; Count_14057EE30* const b = pCount; pCount = t.pCount; t.pCount = b; }
    __forceinline Item_14057EE30& operator=(Item_14057EE30&& t) { Item_14057EE30(static_cast<Item_14057EE30&&>(t)).Swap(*this); return *this; }
    __forceinline ~Item_14057EE30()
    {
        Count_14057EE30* const p = pCount;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
                p->DeleteThis();
        }
    }
};
void sub_0000000140548190(Item_14057EE30* pFirst, Item_14057EE30* pLast);   // 0x0000000140548190
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14057EE30
{
    Item_14057EE30* pFirst;                           // 0x00
    Item_14057EE30* pAssign;                          // 0x08
    Item_14057EE30* pLast;                            // 0x10
};

struct Vector_14057EE30
{
    Item_14057EE30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14057EE30* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14057EE30*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14057EE30**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_14057EE30* CopyRange(Item_14057EE30* p, Item_14057EE30* pEnd, Item_14057EE30* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_14057EE30(static_cast<Item_14057EE30&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14057EE30* pFirst, Item_14057EE30* pLast, Item_14057EE30* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_14057EE30&&>(*--pLast);
    }
    Gap_14057EE30 InsertGap(Item_14057EE30* pWhere, unsigned long long nCount);
};

// 0x000000014057EE30
Gap_14057EE30 Vector_14057EE30::InsertGap(Item_14057EE30* pWhere, unsigned long long nCount)
{
    Gap_14057EE30 tGap;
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
        Item_14057EE30* const pNew = static_cast<Item_14057EE30*>(Allocate(nNew * sizeof(Item_14057EE30), 16));
        Item_14057EE30* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_14057EE30* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_0000000140548190(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
