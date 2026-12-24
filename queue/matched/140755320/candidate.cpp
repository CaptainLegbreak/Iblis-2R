// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140755320
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140755320
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140755320* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140755320* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Text_140755320
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x100];                     // 0x18

    Text_140755320(Text_140755320&& other);   // 0x000000014007E2E0
    void MoveFrom(Text_140755320& tOther);   // 0x000000014007A040
    __forceinline Text_140755320& operator=(Text_140755320&& t) { MoveFrom(t); return *this; }
    __forceinline ~Text_140755320()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Item_140755320
{
    Text_140755320 tText;                           // 0x00
    __int64 n118;                           // 0x118
    __int64 n120;                           // 0x120
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140755320
{
    Item_140755320* pFirst;                           // 0x00
    Item_140755320* pAssign;                          // 0x08
    Item_140755320* pLast;                            // 0x10
};

struct Vector_140755320
{
    Item_140755320* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140755320* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140755320*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140755320**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_140755320* p, Item_140755320* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140755320();
    }
    static __forceinline Item_140755320* CopyRange(Item_140755320* p, Item_140755320* pEnd, Item_140755320* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140755320(static_cast<Item_140755320&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140755320* pFirst, Item_140755320* pLast, Item_140755320* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140755320&&>(*--pLast);
    }
    Gap_140755320 InsertGap(Item_140755320* pWhere, unsigned long long nCount);
};

// 0x0000000140755320
Gap_140755320 Vector_140755320::InsertGap(Item_140755320* pWhere, unsigned long long nCount)
{
    Gap_140755320 tGap;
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
        Item_140755320* const pNew = static_cast<Item_140755320*>(Allocate(nNew * sizeof(Item_140755320), 16));
        Item_140755320* const pFirst = CopyRange(pData, pWhere, pNew);

        CopyRange(pWhere, pData + nOld, (pFirst + nCount));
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
        tGap.pLast = (pFirst + nCount);
    }
    return tGap;
}
