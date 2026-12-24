// iblis: std:c++17
// finds the element with this key in the sorted table, or adds one in its place
#include <new>
struct IMemory_140533080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140533080* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Pair_140533080
{
    void* a;
    void* b;
};
struct Item_140533080
{
    unsigned int n00;                       // 0x00
    Pair_140533080 t08;                             // 0x08

    __forceinline Item_140533080() : n00(0), t08() {}
    __forceinline Item_140533080(const Item_140533080& t) : n00(t.n00), t08(t.t08) {}
    __forceinline Item_140533080& operator=(const Item_140533080& t) { n00 = t.n00; t08 = t.t08; return *this; }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_14054D040
{
    Item_140533080* pFirst;                           // 0x00
    Item_140533080* pAssign;                          // 0x08
    Item_140533080* pLast;                            // 0x10
};

struct Vector_140533080
{
    Item_140533080* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void MoveRange(Item_140533080* p, Item_140533080* pEnd, Item_140533080* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140533080(*p);
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140533080* const pNew = static_cast<Item_140533080*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140533080), 16));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Item_140533080* Place(const unsigned int& nKey);
};

struct Entry_14054D040;
struct Vector_14054D040
{
    Gap_14054D040 InsertGap(Entry_14054D040* pPosition);   // 0x000000014054D040
};

// 0x0000000140533080
Item_140533080* Vector_140533080::Place(const unsigned int& nKey)
{
    Item_140533080* pLower = pData;
    Item_140533080* const pEnd = pData + nSize;
    Item_140533080* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Item_140533080* pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->n00 < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        Item_140533080* const pNew = pData + nSize;
        new (pNew) Item_140533080();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->n00)
        return pLower;
    const long long nAt = pLower - pData;
    const Gap_14054D040 tGap = reinterpret_cast<Vector_14054D040*>(this)->InsertGap(reinterpret_cast<Entry_14054D040*>(pLower));
    Item_140533080* const pLive = tGap.pFirst;
    Item_140533080* const pRaw = tGap.pAssign;
    if (pLive == pRaw)
        new (pRaw) Item_140533080();
    else
        *pLive = Item_140533080();
    return pData + nAt;
}
