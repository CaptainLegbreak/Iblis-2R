// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140BDCBF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140BDCBF0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140BDCBF0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140BDCBF0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct String_1407496C0
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    char aLocal[0x38];                      // 0x18

    String_1407496C0(String_1407496C0&& other);   // 0x00000001407496C0
    void MoveFrom(String_1407496C0& tOther);   // 0x000000014007A040
    __forceinline String_1407496C0& operator=(String_1407496C0&& t) { MoveFrom(t); return *this; }
    __forceinline ~String_1407496C0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
struct Object_140B930C0;
struct Object_140483EF0;
struct Tail_140BDCBF0;
Object_140B930C0* sub_0000000140B930C0(Object_140B930C0* pThis, const Object_140B930C0* pOther);   // 0x0000000140B930C0
Tail_140BDCBF0* sub_0000000140BCD1B0(Tail_140BDCBF0* pThis, Tail_140BDCBF0* pOther);   // 0x0000000140BCD1B0
void sub_0000000140483EF0(Object_140483EF0* pThis);   // 0x0000000140483EF0
// The element's second part, moved and freed by its own functions.
struct Tail_140BDCBF0
{
    char aData[0x180];                      // 0x00

    __forceinline Tail_140BDCBF0(Tail_140BDCBF0&& tOther)
    {
        sub_0000000140B930C0(reinterpret_cast<Object_140B930C0*>(this), reinterpret_cast<const Object_140B930C0*>(&tOther));
    }
    __forceinline Tail_140BDCBF0& operator=(Tail_140BDCBF0&& tOther)
    {
        return *sub_0000000140BCD1B0(this, &tOther);
    }
    __forceinline ~Tail_140BDCBF0() { sub_0000000140483EF0(reinterpret_cast<Object_140483EF0*>(this)); }
};
struct Item_140BDCBF0
{
    String_1407496C0 tText;                 // 0x00
    Tail_140BDCBF0 tTail;                   // 0x50
    __int64 n1F0;                           // 0x1F0
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140BDCBF0
{
    Item_140BDCBF0* pFirst;                           // 0x00
    Item_140BDCBF0* pAssign;                          // 0x08
    Item_140BDCBF0* pLast;                            // 0x10
};

struct Vector_140BDCBF0
{
    Item_140BDCBF0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140BDCBF0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140BDCBF0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140BDCBF0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_140BDCBF0* p, Item_140BDCBF0* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140BDCBF0();
    }
    static __forceinline Item_140BDCBF0* CopyRange(Item_140BDCBF0* p, Item_140BDCBF0* pEnd, Item_140BDCBF0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140BDCBF0(static_cast<Item_140BDCBF0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140BDCBF0* pFirst, Item_140BDCBF0* pLast, Item_140BDCBF0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140BDCBF0&&>(*--pLast);
    }
    Gap_140BDCBF0 InsertGap(Item_140BDCBF0* pWhere, unsigned long long nCount);
};

// 0x0000000140BDCBF0
Gap_140BDCBF0 Vector_140BDCBF0::InsertGap(Item_140BDCBF0* pWhere, unsigned long long nCount)
{
    Gap_140BDCBF0 tGap;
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
        Item_140BDCBF0* const pNew = static_cast<Item_140BDCBF0*>(Allocate(nNew * sizeof(Item_140BDCBF0), 16));
        Item_140BDCBF0* const pFirst = CopyRange(pData, pWhere, pNew);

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
