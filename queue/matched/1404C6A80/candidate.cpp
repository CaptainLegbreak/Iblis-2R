// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1404C6A80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404C6A80
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404C6A80* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404C6A80* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_1404C6A80
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    void* a18[20];                          // 0x18

    Item_1404C6A80(Item_1404C6A80&& other);   // 0x000000014025D300
    void MoveFrom(Item_1404C6A80& tOther);   // 0x000000014007A040
    __forceinline ~Item_1404C6A80()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404C6A80
{
    Item_1404C6A80* pFirst;                           // 0x00
    Item_1404C6A80* pAssign;                          // 0x08
    Item_1404C6A80* pLast;                            // 0x10
};

struct Vector_1404C6A80
{
    Item_1404C6A80* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1404C6A80* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_1404C6A80*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1404C6A80**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1404C6A80* p, Item_1404C6A80* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1404C6A80();
    }
    static __forceinline Item_1404C6A80* CopyRange(Item_1404C6A80* p, Item_1404C6A80* pEnd, Item_1404C6A80* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            new (pTo) Item_1404C6A80(static_cast<Item_1404C6A80&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1404C6A80* pFirst, Item_1404C6A80* pLast, Item_1404C6A80* pTo)
    {
        while (pLast != pFirst)
            (--pTo)->MoveFrom(*--pLast);
    }
    Gap_1404C6A80 InsertGap(Item_1404C6A80* pWhere, unsigned long long nWanted);
};

// 0x00000001404C6A80
Gap_1404C6A80 Vector_1404C6A80::InsertGap(Item_1404C6A80* pWhere, unsigned long long nWanted)
{ Item_1404C6A80*& l_pWhere = pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1404C6A80 tGap;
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
        Item_1404C6A80* const pNew = static_cast<Item_1404C6A80*>(Allocate(nNew * sizeof(Item_1404C6A80), 16));
        Item_1404C6A80* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_1404C6A80* const pAfter = pFirst + nCount;
        CopyRange(l_pWhere, pData + nOld, pAfter);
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
