// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1404B0720
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404B0720
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404B0720* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404B0720* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Text_1404B0720
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x20];                      // 0x18

    Text_1404B0720(Text_1404B0720&& other);   // 0x00000001401F2C90
    void MoveFrom(Text_1404B0720& tOther);   // 0x000000014007A040
    __forceinline Text_1404B0720& operator=(Text_1404B0720&& t) { MoveFrom(t); return *this; }
    __forceinline ~Text_1404B0720()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_1404B0720
{
    int n00;                                // 0x00
    Text_1404B0720 tText;                           // 0x08
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404B0720
{
    Item_1404B0720* pFirst;                           // 0x00
    Item_1404B0720* pAssign;                          // 0x08
    Item_1404B0720* pLast;                            // 0x10
};

struct Vector_1404B0720
{
    Item_1404B0720* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404B0720* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404B0720*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404B0720**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1404B0720* p, Item_1404B0720* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1404B0720();
    }
    static __forceinline Item_1404B0720* CopyRange(Item_1404B0720* p, Item_1404B0720* pEnd, Item_1404B0720* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1404B0720(static_cast<Item_1404B0720&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1404B0720* pFirst, Item_1404B0720* pLast, Item_1404B0720* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1404B0720&&>(*--pLast);
    }
    Gap_1404B0720 InsertGap(Item_1404B0720* pWhere, unsigned long long nWanted);
};

// 0x00000001404B0720
Gap_1404B0720 Vector_1404B0720::InsertGap(Item_1404B0720* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1404B0720 tGap;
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
        Item_1404B0720* const pNew = static_cast<Item_1404B0720*>(Allocate(nNew * sizeof(Item_1404B0720), 16));
        Item_1404B0720* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1404B0720* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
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
