// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_1409AB8F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
// iblis: differs the same object, seen through the types this unit names

IMemory_1409AB8F0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same object, seen through the types this unit names
struct List_1409AB8F0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    long long nRoom;                        // 0x10, top bit: not its own memory

    void sub_00000001401EBDB0(List_1409AB8F0* pOther);   // 0x00000001401EBDB0
    __forceinline List_1409AB8F0() : pItems(nullptr), nCount(0), nRoom(0) {}
    __forceinline ~List_1409AB8F0()
    {
        if (nRoom >= 0)
            sub_0000000140BB4BD0()->Free(pItems);
    }
    __forceinline void Free()
    {
        if (nRoom >= 0)
        {
            void* const pOld = pItems;
            sub_0000000140BB4BD0()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_1409AB8F0& operator=(List_1409AB8F0&& t)
    {
        if (this != &t)
        {
            Free();
            sub_00000001401EBDB0(&t);
        }
        return *this;
    }
};
struct Item_1409AB8F0
{
    int n00;                                // 0x00
    List_1409AB8F0 tList;                           // 0x08

    __forceinline Item_1409AB8F0() : n00(0) {}
    __forceinline Item_1409AB8F0& operator=(Item_1409AB8F0&& t) { n00 = t.n00; tList = static_cast<List_1409AB8F0&&>(t.tList); return *this; }
};
Item_1409AB8F0* sub_00000001409AC360(Item_1409AB8F0* pFirst, Item_1409AB8F0* pLast, Item_1409AB8F0* pTo);   // 0x00000001409AC360
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140979C10(Item_1409AB8F0* pFirst, Item_1409AB8F0* pLast);   // 0x0000000140979C10
// iblis: differs the same object, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409AB8F0
{
    Item_1409AB8F0* pFirst;                           // 0x00
    Item_1409AB8F0* pAssign;                          // 0x08
    Item_1409AB8F0* pLast;                            // 0x10
};

struct Vector_1409AB8F0
{
    Item_1409AB8F0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_1409AB8F0*>((IMemory_1409AB8F0**)&g_0000000141D0CEA0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1409AB8F0* const pNew = static_cast<Item_1409AB8F0*>(Allocate(nNew * sizeof(Item_1409AB8F0), 8));
            sub_00000001409AC360(pData, pData + nSize, pNew);
            sub_0000000140979C10(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_1409AB8F0*>((IMemory_1409AB8F0**)&g_0000000141D0CEA0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    static __forceinline void MoveBackward(Item_1409AB8F0* pFirst, Item_1409AB8F0* pLast, Item_1409AB8F0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1409AB8F0&&>(*--pLast);
    }
    __declspec(noinline) Gap_1409AB8F0 sub_00000001409ABD60(Item_1409AB8F0* pWhere);
    Item_1409AB8F0* Place(const int& nKey);
};

// 0x00000001409ABD60
Gap_1409AB8F0 Vector_1409AB8F0::sub_00000001409ABD60(Item_1409AB8F0* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1409AB8F0 tGap;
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
        Item_1409AB8F0* const pNew = static_cast<Item_1409AB8F0*>(Allocate(nNew * sizeof(Item_1409AB8F0), 8));
        Item_1409AB8F0* const pFirst = sub_00000001409AC360(pData, pWhere, pNew);
        Item_1409AB8F0* const pAfter = pFirst + nCount;
        sub_00000001409AC360(pWhere, pData + nOld, pAfter);
        sub_0000000140979C10(pData, pData + nOld);
        if (!bNotOwned && pData)
        {
            void* const pMemory = pData;
            reinterpret_cast<IMemory_1409AB8F0*>((IMemory_1409AB8F0**)&g_0000000141D0CEA0)->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}

// Finds the element with this key in the sorted array, or adds an empty one in its place.
// 0x00000001409AB8F0
Item_1409AB8F0* Vector_1409AB8F0::Place(const int& nKey)
{
    Item_1409AB8F0* pLower = pData;
    Item_1409AB8F0* const pEnd = pData + nSize;
    Item_1409AB8F0* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_1409AB8F0* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1409AB8F0* const pNew = pData + nSize;
        new (pNew) Item_1409AB8F0();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_1409AB8F0 tGap = sub_00000001409ABD60(pLower);
    Item_1409AB8F0* const pLive = tGap.pFirst;
    Item_1409AB8F0* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1409AB8F0();
    else
        *pLive = Item_1409AB8F0();
    return pData + nAt;
}
