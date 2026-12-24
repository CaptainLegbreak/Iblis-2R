// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1405D53C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1405D53C0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1405D53C0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1405D53C0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

#include <xmmintrin.h>
struct Item_1405D53C0
{
    __m128 a00[3];                          // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405D53C0
{
    Item_1405D53C0* pFirst;                           // 0x00
    Item_1405D53C0* pAssign;                          // 0x08
    Item_1405D53C0* pLast;                            // 0x10
};

struct Vector_1405D53C0
{
    Item_1405D53C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1405D53C0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1405D53C0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1405D53C0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_1405D53C0* CopyRange(Item_1405D53C0* p, Item_1405D53C0* pEnd, Item_1405D53C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1405D53C0* pFirst, Item_1405D53C0* pLast, Item_1405D53C0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1405D53C0 InsertGap(Item_1405D53C0* pWhere, unsigned long long nCount);
};

// 0x00000001405D53C0
Gap_1405D53C0 Vector_1405D53C0::InsertGap(Item_1405D53C0* pWhere, unsigned long long nCount)
{
    Gap_1405D53C0 tGap;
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
        Item_1405D53C0* const pNew = static_cast<Item_1405D53C0*>(Allocate(nNew * sizeof(Item_1405D53C0), 16));
        Item_1405D53C0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1405D53C0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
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
