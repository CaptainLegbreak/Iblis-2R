// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140B954C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140B954C0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140B954C0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140B954C0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Name_140B954C0
{
    void* a00[5];                           // 0x00
};
struct Text_140B954C0
{
    void* a00[10];                          // 0x00
};
struct Object_140B8AA90
{
    void* a00[52];                          // 0x00

    Object_140B8AA90(const Object_140B8AA90& other);   // 0x0000000140B8AA90
};
struct View_140B954C0
{
    const char* pData;                      // 0x00
    __int64 nSize;                          // 0x08
};
void sub_000000014005CDB0(Name_140B954C0* pTo, const char* pFrom, __int64 nLength);   // 0x000000014005CDB0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140B87920(Text_140B954C0* pTo, const Text_140B954C0* pFrom);   // 0x0000000140B87920
// iblis: differs the same function, seen through the types this unit names
struct Maybe_140B954C0
{
    Text_140B954C0 tText;                           // 0x00
    bool bThere;                            // 0x50

    __forceinline Maybe_140B954C0(const Maybe_140B954C0& t) : bThere(t.bThere)
    {
        if (bThere)
            sub_0000000140B87920(&tText, &t.tText);
    }
};
struct Item_140B954C0
{
    Name_140B954C0 tName;                           // 0x00
    Maybe_140B954C0 tMaybe;                         // 0x28
    __int64 n80;                            // 0x80
    Object_140B8AA90 tTail;                           // 0x88

};
Item_140B954C0* sub_0000000140B95720(Item_140B954C0* pFirst, Item_140B954C0* pLast, Item_140B954C0* pTo);   // 0x0000000140B95720
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140B923C0(Item_140B954C0* pTo, Item_140B954C0* pFrom);   // 0x0000000140B923C0
void sub_000000014063F490(Item_140B954C0* pFirst, Item_140B954C0* pLast);   // 0x000000014063F490
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140B954C0
{
    Item_140B954C0* pFirst;                           // 0x00
    Item_140B954C0* pAssign;                          // 0x08
    Item_140B954C0* pLast;                            // 0x10
};

struct Vector_140B954C0
{
    Item_140B954C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140B954C0* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140B954C0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140B954C0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140B954C0* CopyRange(Item_140B954C0* p, Item_140B954C0* pEnd, Item_140B954C0* pTo)
    {
        while (p != pEnd)
        {
            sub_000000014005CDB0(&pTo->tName, *reinterpret_cast<const char* const*>(p), reinterpret_cast<const __int64*>(p)[1]);
            new (&pTo->tMaybe) Maybe_140B954C0(p->tMaybe);
            pTo->n80 = p->n80;
            new (&pTo->tTail) Object_140B8AA90(p->tTail);
            ++p;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140B954C0* pFirst, Item_140B954C0* pLast, Item_140B954C0* pTo)
    {
        while (pLast != pFirst)
            sub_0000000140B923C0(--pTo, --pLast);
    }
    Gap_140B954C0 InsertGap(Item_140B954C0* pWhere, unsigned long long nCount);
};

// 0x0000000140B954C0
Gap_140B954C0 Vector_140B954C0::InsertGap(Item_140B954C0* pWhere, unsigned long long nCount)
{
    Gap_140B954C0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140B95720(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Item_140B954C0* const pNew = static_cast<Item_140B954C0*>(Allocate(nNew * sizeof(Item_140B954C0), 16));
        Item_140B954C0* const pFirst = sub_0000000140B95720(pData, pWhere, pNew);
        sub_0000000140B95720(pWhere, pData + nOld, pFirst + nCount);
        sub_000000014063F490(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}
