// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140C57FF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C57FF0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C57FF0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C57FF0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct String_1407B9370
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x38];                      // 0x18

    String_1407B9370(String_1407B9370&& other);   // 0x00000001407B9370
    void MoveFrom(String_1407B9370& tOther);   // 0x0000000140088E90
    __forceinline String_1407B9370& operator=(String_1407B9370&& t) { MoveFrom(t); return *this; }
    __forceinline ~String_1407B9370()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};
struct Object_140C0DD90;
struct Object_14008D240;
struct Tail_140C57FF0;
Object_140C0DD90* sub_0000000140C0DD90(Object_140C0DD90* pThis, const Object_140C0DD90* pOther);   // 0x0000000140C0DD90
Tail_140C57FF0* sub_0000000140C485E0(Tail_140C57FF0* pThis, Tail_140C57FF0* pOther);   // 0x0000000140C485E0
void sub_000000014008D240(Object_14008D240* pThis);   // 0x000000014008D240
// The element's second part, moved and freed by its own functions.
struct Tail_140C57FF0
{
    char aData[0x1A0];                      // 0x00

    __forceinline Tail_140C57FF0(Tail_140C57FF0&& tOther)
    {
        sub_0000000140C0DD90(reinterpret_cast<Object_140C0DD90*>(this), reinterpret_cast<const Object_140C0DD90*>(&tOther));
    }
    __forceinline Tail_140C57FF0& operator=(Tail_140C57FF0&& tOther)
    {
        return *sub_0000000140C485E0(this, &tOther);
    }
    __forceinline ~Tail_140C57FF0() { sub_000000014008D240(reinterpret_cast<Object_14008D240*>(this)); }
};
struct Item_140C57FF0
{
    String_1407B9370 tText;                 // 0x00
    Tail_140C57FF0 tTail;                   // 0x50
    __int64 n1F0;                           // 0x1F0
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C57FF0
{
    Item_140C57FF0* pFirst;                           // 0x00
    Item_140C57FF0* pAssign;                          // 0x08
    Item_140C57FF0* pLast;                            // 0x10
};

struct Vector_140C57FF0
{
    Item_140C57FF0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C57FF0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C57FF0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C57FF0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_140C57FF0* p, Item_140C57FF0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140C57FF0();
    }
    static __forceinline Item_140C57FF0* CopyRange(Item_140C57FF0* p, Item_140C57FF0* pEnd, Item_140C57FF0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140C57FF0(static_cast<Item_140C57FF0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140C57FF0* pFirst, Item_140C57FF0* pLast, Item_140C57FF0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140C57FF0&&>(*--pLast);
    }
    Gap_140C57FF0 InsertGap(Item_140C57FF0* pWhere, unsigned long long nCount);
};

// 0x0000000140C57FF0
Gap_140C57FF0 Vector_140C57FF0::InsertGap(Item_140C57FF0* pWhere, unsigned long long nCount)
{
    Gap_140C57FF0 tGap;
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
        Item_140C57FF0* const pNew = static_cast<Item_140C57FF0*>(Allocate(nNew * sizeof(Item_140C57FF0), 16));
        Item_140C57FF0* const pFirst = CopyRange(pData, pWhere, pNew);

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
