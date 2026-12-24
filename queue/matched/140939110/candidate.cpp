// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140939110
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

IMemory_140939110* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names
struct List_140939110
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_140939110* pOther);   // 0x00000001401A97E0
    __forceinline List_140939110() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_140939110(List_140939110&& t) : List_140939110() { Assign(&t); }
    __forceinline ~List_140939110()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_140939110& operator=(List_140939110&& t)
    {
        if (this != &t)
        {
            if (!bBorrowed)
            {
                void* const pOld = pItems;
                sub_0000000140B3AC60()->Free(pOld);
                pItems = nullptr;
            }
            Assign(&t);
        }
        return *this;
    }
};
struct Item_140939110
{
    int n00;                                // 0x00
    List_140939110 tList;                           // 0x08

    __forceinline Item_140939110& operator=(Item_140939110&& t)
    {
        n00 = t.n00;
        tList = static_cast<List_140939110&&>(t.tList);
        return *this;
    }
};
Item_140939110* sub_0000000140939710(Item_140939110* pFirst, Item_140939110* pLast, Item_140939110* pTo);   // 0x0000000140939710
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140843D40(Item_140939110* pFirst, Item_140939110* pLast);   // 0x0000000140843D40
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140939110
{
    Item_140939110* pFirst;                           // 0x00
    Item_140939110* pAssign;                          // 0x08
    Item_140939110* pLast;                            // 0x10
};

struct Vector_140939110
{
    Item_140939110* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140939110*>((IMemory_140939110**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveBackward(Item_140939110* pFirst, Item_140939110* pLast, Item_140939110* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140939110&&>(*--pLast);
    }
    Gap_140939110 InsertGap(Item_140939110* pWhere);
};

// 0x0000000140939110
Gap_140939110 Vector_140939110::InsertGap(Item_140939110* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140939110 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140939710(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            sub_0000000140939710(pWhere, pData + nOld, pData + (nIndex + nCount));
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
        Item_140939110* const pNew = static_cast<Item_140939110*>(Allocate(nNew * sizeof(Item_140939110), 8));
        Item_140939110* const pFirst = sub_0000000140939710(pData, pWhere, pNew);
        Item_140939110* const pAfter = pFirst + nCount;
        sub_0000000140939710(pWhere, pData + nOld, pAfter);
        sub_0000000140843D40(pData, pData + nOld);
        if (!bNotOwned && pData)
        {
            void* const pMemory = pData;
            reinterpret_cast<IMemory_140939110*>((IMemory_140939110**)&g_0000000141C1DCD0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
