// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_140938CA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

IMemory_140938CA0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same object, seen through the types this unit names
struct List_140938CA0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    long long nRoom;                        // 0x10, top bit: not its own memory

    void sub_00000001401A97E0(List_140938CA0* pOther);   // 0x00000001401A97E0
    __forceinline List_140938CA0() : pItems(nullptr), nCount(0), nRoom(0) {}
    __forceinline ~List_140938CA0()
    {
        if (nRoom >= 0)
            sub_0000000140B3AC60()->Free(pItems);
    }
    __forceinline void Free()
    {
        if (nRoom >= 0)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_140938CA0& operator=(List_140938CA0&& t)
    {
        if (this != &t)
        {
            Free();
            sub_00000001401A97E0(&t);
        }
        return *this;
    }
};
struct Item_140938CA0
{
    int n00;                                // 0x00
    List_140938CA0 tList;                           // 0x08

    __forceinline Item_140938CA0() : n00(0) {}
    __forceinline Item_140938CA0& operator=(Item_140938CA0&& t) { n00 = t.n00; tList = static_cast<List_140938CA0&&>(t.tList); return *this; }
};
Item_140938CA0* sub_0000000140939710(Item_140938CA0* pFirst, Item_140938CA0* pLast, Item_140938CA0* pTo);   // 0x0000000140939710
// iblis: differs the same object, seen through the types this unit names
void sub_0000000140843D40(Item_140938CA0* pFirst, Item_140938CA0* pLast);   // 0x0000000140843D40
// iblis: differs the same object, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140938CA0
{
    Item_140938CA0* pFirst;                           // 0x00
    Item_140938CA0* pAssign;                          // 0x08
    Item_140938CA0* pLast;                            // 0x10
};

struct Vector_140938CA0
{
    Item_140938CA0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        return !nBytes ? nullptr : reinterpret_cast<IMemory_140938CA0*>((IMemory_140938CA0**)&g_0000000141C1DCD0)->Allocate(nBytes, nAlignment);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140938CA0* const pNew = static_cast<Item_140938CA0*>(Allocate(nNew * sizeof(Item_140938CA0), 8));
            sub_0000000140939710(pData, pData + nSize, pNew);
            sub_0000000140843D40(pData, pData + nSize);
            if (!bNotOwned && pData)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140938CA0*>((IMemory_140938CA0**)&g_0000000141C1DCD0)->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    static __forceinline void MoveBackward(Item_140938CA0* pFirst, Item_140938CA0* pLast, Item_140938CA0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140938CA0&&>(*--pLast);
    }
    __declspec(noinline) Gap_140938CA0 sub_0000000140939110(Item_140938CA0* pWhere);
    Item_140938CA0* Place(const int& nKey);
};

// 0x0000000140939110
Gap_140938CA0 Vector_140938CA0::sub_0000000140939110(Item_140938CA0* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140938CA0 tGap;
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
        Item_140938CA0* const pNew = static_cast<Item_140938CA0*>(Allocate(nNew * sizeof(Item_140938CA0), 8));
        Item_140938CA0* const pFirst = sub_0000000140939710(pData, pWhere, pNew);
        Item_140938CA0* const pAfter = pFirst + nCount;
        sub_0000000140939710(pWhere, pData + nOld, pAfter);
        sub_0000000140843D40(pData, pData + nOld);
        if (!bNotOwned && pData)
        {
            void* const pMemory = pData;
            reinterpret_cast<IMemory_140938CA0*>((IMemory_140938CA0**)&g_0000000141C1DCD0)->Free(pMemory);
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
// 0x0000000140938CA0
Item_140938CA0* Vector_140938CA0::Place(const int& nKey)
{
    Item_140938CA0* pLower = pData;
    Item_140938CA0* const pEnd = pData + nSize;
    Item_140938CA0* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_140938CA0* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_140938CA0* const pNew = pData + nSize;
        new (pNew) Item_140938CA0();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_140938CA0 tGap = sub_0000000140939110(pLower);
    Item_140938CA0* const pLive = tGap.pFirst;
    Item_140938CA0* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_140938CA0();
    else
        *pLive = Item_140938CA0();
    return pData + nAt;
}
