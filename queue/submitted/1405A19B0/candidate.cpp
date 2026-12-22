// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_1405A19B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1405A19B0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Pair_1405A19B0
{
    void* a;
    void* b;
};
struct Item_1405A19B0
{
    unsigned int n00;                       // 0x00
    Pair_1405A19B0 t08;                             // 0x08

    __forceinline Item_1405A19B0() : n00(0), t08() {}
    __forceinline Item_1405A19B0(const Item_1405A19B0& t) : n00(t.n00), t08(t.t08) {}
    __forceinline Item_1405A19B0& operator=(const Item_1405A19B0& t) { n00 = t.n00; t08 = t.t08; return *this; }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1405BBB10
{
    Item_1405A19B0* pFirst;                           // 0x00
    Item_1405A19B0* pAssign;                          // 0x08
    Item_1405A19B0* pLast;                            // 0x10
};

struct Vector_1405A19B0
{
    Item_1405A19B0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_1405A19B0* p, Item_1405A19B0* pEnd, Item_1405A19B0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1405A19B0(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1405A19B0* const pNew = static_cast<Item_1405A19B0*>(sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Item_1405A19B0), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_1405A19B0* Place(const unsigned int& nKey);
};

struct Entry_1405BBB10;
struct Vector_1405BBB10
{
    Gap_1405BBB10 InsertGap(Entry_1405BBB10* pPosition);   // 0x00000001405BBB10
};

// 0x00000001405A19B0
Item_1405A19B0* Vector_1405A19B0::Place(const unsigned int& nKey)
{
    Item_1405A19B0* pLower = pData;
    Item_1405A19B0* const pEnd = pData + nSize;
    Item_1405A19B0* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_1405A19B0* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_1405A19B0* const pNew = pData + nSize;
        new (pNew) Item_1405A19B0();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_1405BBB10 tGap = reinterpret_cast<Vector_1405BBB10*>(this)->InsertGap(reinterpret_cast<Entry_1405BBB10*>(pLower));
    Item_1405A19B0* const pLive = tGap.pFirst;
    Item_1405A19B0* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_1405A19B0();
    else
        *pLive = Item_1405A19B0();
    return pData + nAt;
}
