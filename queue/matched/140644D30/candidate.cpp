// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140644D30
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140644D30
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140644D30* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140644D30* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

#include <xmmintrin.h>
struct Item_140644D30
{
    __m128 a00[3];                          // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140644D30
{
    Item_140644D30* pFirst;                           // 0x00
    Item_140644D30* pAssign;                          // 0x08
    Item_140644D30* pLast;                            // 0x10
};

struct Vector_140644D30
{
    Item_140644D30* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140644D30* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140644D30*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140644D30**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140644D30* CopyRange(Item_140644D30* p, Item_140644D30* pEnd, Item_140644D30* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140644D30* pFirst, Item_140644D30* pLast, Item_140644D30* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140644D30 InsertGap(Item_140644D30* pWhere, unsigned long long nCount);
};

// 0x0000000140644D30
Gap_140644D30 Vector_140644D30::InsertGap(Item_140644D30* pWhere, unsigned long long nCount)
{
    Gap_140644D30 tGap;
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
        Item_140644D30* const pNew = static_cast<Item_140644D30*>(Allocate(nNew * sizeof(Item_140644D30), 16));
        Item_140644D30* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140644D30* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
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
