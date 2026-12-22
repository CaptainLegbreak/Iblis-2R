// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1407C5FA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1407C5FA0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1407C5FA0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1407C5FA0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Text_1407C5FA0
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x100];                     // 0x18

    Text_1407C5FA0(Text_1407C5FA0&& other);   // 0x000000014008D9D0
    void MoveFrom(Text_1407C5FA0& tOther);   // 0x0000000140088E90
    __forceinline Text_1407C5FA0& operator=(Text_1407C5FA0&& t) { MoveFrom(t); return *this; }
    __forceinline ~Text_1407C5FA0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Item_1407C5FA0
{
    Text_1407C5FA0 tText;                           // 0x00
    __int64 n118;                           // 0x118
    __int64 n120;                           // 0x120
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1407C5FA0
{
    Item_1407C5FA0* pFirst;                           // 0x00
    Item_1407C5FA0* pAssign;                          // 0x08
    Item_1407C5FA0* pLast;                            // 0x10
};

struct Vector_1407C5FA0
{
    Item_1407C5FA0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1407C5FA0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1407C5FA0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1407C5FA0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1407C5FA0* p, Item_1407C5FA0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1407C5FA0();
    }
    static __forceinline Item_1407C5FA0* CopyRange(Item_1407C5FA0* p, Item_1407C5FA0* pEnd, Item_1407C5FA0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1407C5FA0(static_cast<Item_1407C5FA0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1407C5FA0* pFirst, Item_1407C5FA0* pLast, Item_1407C5FA0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1407C5FA0&&>(*--pLast);
    }
    Gap_1407C5FA0 InsertGap(Item_1407C5FA0* pWhere, unsigned long long nCount);
};

// 0x00000001407C5FA0
Gap_1407C5FA0 Vector_1407C5FA0::InsertGap(Item_1407C5FA0* pWhere, unsigned long long nCount)
{
    Gap_1407C5FA0 tGap;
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
        Item_1407C5FA0* const pNew = static_cast<Item_1407C5FA0*>(Allocate(nNew * sizeof(Item_1407C5FA0), 16));
        Item_1407C5FA0* const pFirst = CopyRange(pData, pWhere, pNew);

        CopyRange(pWhere, pData + nOld, (pFirst + nCount));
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
        tGap.pLast = (pFirst + nCount);
    }
    return tGap;
}
