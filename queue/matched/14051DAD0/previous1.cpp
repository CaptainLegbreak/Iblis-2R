// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_14051DAD0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14051DAD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct List_14051DAD0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_14051DAD0* pOther);   // 0x00000001401EBDB0
    __forceinline List_14051DAD0() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_14051DAD0(List_14051DAD0&& t) : List_14051DAD0() { Assign(&t); }
    __forceinline ~List_14051DAD0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_14051DAD0& operator=(List_14051DAD0&& t)
    {
        if (this != &t)
        {
            if (!bBorrowed)
            {
                void* const pOld = pItems;
                sub_0000000140BB4BD0()->Free(pOld);
                pItems = nullptr;
            }
            Assign(&t);
        }
        return *this;
    }
};
struct String_140088E90
{
    void* a00[11];                          // 0x00

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Item_14051DAD0
{
    String_140088E90 tPart;                 // 0x00
    List_14051DAD0 tList;                           // 0x58

    __forceinline Item_14051DAD0& operator=(Item_14051DAD0&& t)
    {
        tPart.MoveFrom(t.tPart);
        tList = static_cast<List_14051DAD0&&>(t.tList);
        return *this;
    }
};
void sub_000000014051E6F0(Item_14051DAD0* pTo, Item_14051DAD0* pFrom);   // 0x000000014051E6F0
// iblis: differs the same function, seen through the types this unit names
void sub_000000014051E470(Item_14051DAD0* pFirst, Item_14051DAD0* pLast);   // 0x000000014051E470
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14051DAD0
{
    Item_14051DAD0* pFirst;                           // 0x00
    Item_14051DAD0* pAssign;                          // 0x08
    Item_14051DAD0* pLast;                            // 0x10
};

struct Vector_14051DAD0
{
    Item_14051DAD0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_14051DAD0* CopyRange(Item_14051DAD0* p, Item_14051DAD0* pEnd, Item_14051DAD0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            sub_000000014051E6F0(pTo, p);
        return pTo;
    }
    static __forceinline void MoveBackward(Item_14051DAD0* pFirst, Item_14051DAD0* pLast, Item_14051DAD0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_14051DAD0&&>(*--pLast);
    }
    Gap_14051DAD0 InsertGap(Item_14051DAD0* pWhere, unsigned long long nWanted);
};

// 0x000000014051DAD0
Gap_14051DAD0 Vector_14051DAD0::InsertGap(Item_14051DAD0* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_14051DAD0 tGap;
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
        Item_14051DAD0* const pNew = static_cast<Item_14051DAD0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_14051DAD0), 16));
        Item_14051DAD0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_14051DAD0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_000000014051E470(pData, pData + nOld);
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
