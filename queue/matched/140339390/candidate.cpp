// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140339390
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140339390
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140339390* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140339390* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct List_140339390
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void sub_000000014024D5D0(List_140339390* pOther);   // 0x000000014024D5D0
    __forceinline List_140339390() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_140339390(List_140339390&& t) : List_140339390() { sub_000000014024D5D0(&t); }
    __forceinline ~List_140339390()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_140339390& operator=(List_140339390&& t)
    {
        if (this != &t)
        {
            if (!bBorrowed)
            {
                struct W_pOld_1 { void* v; }; W_pOld_1 w_pOld; w_pOld.v = pItems;
                sub_0000000140BB4BD0()->Free(w_pOld.v);
                pItems = nullptr;
            }
            sub_000000014024D5D0(&t);
        }
        return *this;
    }
};
struct Part_140339390
{
    List_140339390 tList;                           // 0x00
    void* a18[3];                           // 0x18
    int n30;                                // 0x30

    __forceinline Part_140339390& operator=(Part_140339390&& t)
    {
        tList = static_cast<List_140339390&&>(t.tList);
        n30 = t.n30;
        return *this;
    }
};
struct Item_140339390
{
    int n00;                                // 0x00
    Part_140339390 tPart;                           // 0x08
};
Item_140339390* sub_00000001403397B0(Item_140339390* pFirst, Item_140339390* pLast, Item_140339390* pTo);   // 0x00000001403397B0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140087250(Item_140339390* pFirst, Item_140339390* pLast);   // 0x0000000140087250
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140339390
{
    Item_140339390* pFirst;                           // 0x00
    Item_140339390* pAssign;                          // 0x08
    Item_140339390* pLast;                            // 0x10
};

struct Vector_140339390
{
    Item_140339390* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140339390* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140339390*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140339390**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140339390* CopyTo(Item_140339390* const& pA, Item_140339390* const& pB, Item_140339390* const& pC) { return sub_00000001403397B0(pA, pB, pC); }
    static __forceinline void MoveBackward(Item_140339390* pFirst, Item_140339390* pLast, Item_140339390* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140339390&&>(*--pLast);
    }
    Gap_140339390 InsertGap(Item_140339390* pWhere);
};

// 0x0000000140339390
Gap_140339390 Vector_140339390::InsertGap(Item_140339390* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140339390 tGap;
    Item_140339390* const pBegin = pData;
    const unsigned long long nIndex = pWhere - pBegin;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyTo(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            CopyTo(pWhere, pData + nOld, pData + (nIndex + nCount));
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
        Item_140339390* const pNew = static_cast<Item_140339390*>(Allocate(nNew * sizeof(Item_140339390), 16));
        Item_140339390* const pFirst = CopyTo(pData, pWhere, pNew);
        Item_140339390* const pAfter = pFirst + nCount;
        CopyTo(pWhere, pData + nOld, pAfter);
        sub_0000000140087250(pData, pData + nOld);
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
