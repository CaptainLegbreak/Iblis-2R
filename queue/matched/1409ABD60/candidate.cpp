// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1409ABD60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same global, seen through the types this unit names

IMemory_1409ABD60* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names
struct List_1409ABD60
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_1409ABD60* pOther);   // 0x00000001401EBDB0
    __forceinline List_1409ABD60() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_1409ABD60(List_1409ABD60&& t) : List_1409ABD60() { Assign(&t); }
    __forceinline ~List_1409ABD60()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_1409ABD60& operator=(List_1409ABD60&& t)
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
struct Item_1409ABD60
{
    int n00;                                // 0x00
    List_1409ABD60 tList;                           // 0x08

    __forceinline Item_1409ABD60& operator=(Item_1409ABD60&& t)
    {
        n00 = t.n00;
        tList = static_cast<List_1409ABD60&&>(t.tList);
        return *this;
    }
};
Item_1409ABD60* sub_00000001409AC360(Item_1409ABD60* pFirst, Item_1409ABD60* pLast, Item_1409ABD60* pTo);   // 0x00000001409AC360
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140979C10(Item_1409ABD60* pFirst, Item_1409ABD60* pLast);   // 0x0000000140979C10
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409ABD60
{
    Item_1409ABD60* pFirst;                           // 0x00
    Item_1409ABD60* pAssign;                          // 0x08
    Item_1409ABD60* pLast;                            // 0x10
};

struct Vector_1409ABD60
{
    Item_1409ABD60* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1409ABD60*>((IMemory_1409ABD60**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    static __forceinline void MoveBackward(Item_1409ABD60* pFirst, Item_1409ABD60* pLast, Item_1409ABD60* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1409ABD60&&>(*--pLast);
    }
    Gap_1409ABD60 InsertGap(Item_1409ABD60* pWhere);
};

// 0x00000001409ABD60
Gap_1409ABD60 Vector_1409ABD60::InsertGap(Item_1409ABD60* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1409ABD60 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_00000001409AC360(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            sub_00000001409AC360(pWhere, pData + nOld, pData + (nIndex + nCount));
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
        Item_1409ABD60* const pNew = static_cast<Item_1409ABD60*>(Allocate(nNew * sizeof(Item_1409ABD60), 8));
        Item_1409ABD60* const pFirst = sub_00000001409AC360(pData, pWhere, pNew);
        Item_1409ABD60* const pAfter = pFirst + nCount;
        sub_00000001409AC360(pWhere, pData + nOld, pAfter);
        sub_0000000140979C10(pData, pData + nOld);
        if (!bNotOwned && pData)
        {
            void* const pMemory = pData;
            reinterpret_cast<IMemory_1409ABD60*>((IMemory_1409ABD60**)&g_0000000141D0CEA0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
