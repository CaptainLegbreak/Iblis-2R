// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140535320
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140535320
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140535320* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140535320* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_140535320
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    void* a18[20];                          // 0x18

    Item_140535320(Item_140535320&& other);   // 0x00000001402A5050
    void MoveFrom(Item_140535320& tOther);   // 0x0000000140088E90
    __forceinline ~Item_140535320()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140535320
{
    Item_140535320* pFirst;                           // 0x00
    Item_140535320* pAssign;                          // 0x08
    Item_140535320* pLast;                            // 0x10
};

struct Vector_140535320
{
    Item_140535320* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140535320* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140535320*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140535320**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_140535320* p, Item_140535320* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140535320();
    }
    static __forceinline Item_140535320* CopyRange(Item_140535320* p, Item_140535320* pEnd, Item_140535320* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_140535320(static_cast<Item_140535320&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140535320* pFirst, Item_140535320* pLast, Item_140535320* pTo)
    {
        while (pLast != pFirst)
            (--pTo)->MoveFrom(*--pLast);
    }
    Gap_140535320 InsertGap(Item_140535320* pWhere, unsigned long long nWanted);
};

// 0x0000000140535320
Gap_140535320 Vector_140535320::InsertGap(Item_140535320* pWhere, unsigned long long nWanted)
{ Item_140535320*& l_pWhere = pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_140535320 tGap;
    const unsigned long long nIndex = l_pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(l_pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = l_pWhere;
            tGap.pAssign = l_pWhere + nCount;
            tGap.pLast = l_pWhere + nCount;
        }
        else
        {
            CopyRange(l_pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = l_pWhere;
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
        Item_140535320* const pNew = static_cast<Item_140535320*>(Allocate(nNew * sizeof(Item_140535320), 16));
        Item_140535320* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_140535320* const pAfter = pFirst + nCount;
        CopyRange(l_pWhere, pData + nOld, pAfter);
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
