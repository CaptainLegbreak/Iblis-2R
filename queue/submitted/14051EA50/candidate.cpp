// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_14051EA50
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_14051EA50
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_14051EA50* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_14051EA50* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Text_14051EA50
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x20];                      // 0x18

    Text_14051EA50(Text_14051EA50&& other);   // 0x0000000140237940
    void MoveFrom(Text_14051EA50& tOther);   // 0x0000000140088E90
    __forceinline Text_14051EA50& operator=(Text_14051EA50&& t) { MoveFrom(t); return *this; }
    __forceinline ~Text_14051EA50()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_14051EA50
{
    int n00;                                // 0x00
    Text_14051EA50 tText;                           // 0x08
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14051EA50
{
    Item_14051EA50* pFirst;                           // 0x00
    Item_14051EA50* pAssign;                          // 0x08
    Item_14051EA50* pLast;                            // 0x10
};

struct Vector_14051EA50
{
    Item_14051EA50* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_14051EA50* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_14051EA50*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_14051EA50**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_14051EA50* p, Item_14051EA50* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_14051EA50();
    }
    static __forceinline Item_14051EA50* CopyRange(Item_14051EA50* p, Item_14051EA50* pEnd, Item_14051EA50* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_14051EA50(static_cast<Item_14051EA50&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14051EA50* pFirst, Item_14051EA50* pLast, Item_14051EA50* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_14051EA50&&>(*--pLast);
    }
    Gap_14051EA50 InsertGap(Item_14051EA50* pWhere, unsigned long long nWanted);
};

// 0x000000014051EA50
Gap_14051EA50 Vector_14051EA50::InsertGap(Item_14051EA50* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_14051EA50 tGap;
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
        Item_14051EA50* const pNew = static_cast<Item_14051EA50*>(Allocate(nNew * sizeof(Item_14051EA50), 16));
        Item_14051EA50* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_14051EA50* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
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
