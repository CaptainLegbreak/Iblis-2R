// iblis: std:c++17
// puts an element into a sorted array, unless an equal one is there
#include <new>

template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);   // 0x00000001415713E0
struct IMemory_140535320
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140535320
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140535320* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140535320* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Item_140535320
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    void* a18[20];                          // 0x18

    Item_140535320(Item_140535320&& other);   // 0x00000001402A5050
    void MoveFrom(Item_140535320& tOther);   // 0x0000000140088E90
    __forceinline ~Item_140535320()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140535320
{
    Item_140535320* pFirst;                 // 0x00
    Item_140535320* pAssign;                // 0x08
    Item_140535320* pLast;                  // 0x10
};
struct Vector_1405355E0
{
    void Reserve(unsigned long long);   // 0x00000001405355E0
};
struct Vector_140535320
{
    Item_140535320* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140535320 InsertGap(Item_140535320* pWhere, unsigned long long nWanted);   // 0x0000000140535320
    Item_140535320* begin() { return pData; }
    Item_140535320* end() { return pData + nSize; }
    __forceinline void Add(Item_140535320&& tItem)
    {
        if (nSize == nCapacity)
            reinterpret_cast<Vector_1405355E0*>(this)->Reserve(nCapacity + 1);
        new (static_cast<void*>(pData + nSize)) Item_140535320(static_cast<Item_140535320&&>(tItem));
        ++nSize;
    }
    __forceinline Item_140535320* InsertAt(Item_140535320* pWhere, Item_140535320&& tItem)
    {
        const long long nIndex = pWhere - pData;
        if (pWhere == pData + nSize)
            Add(static_cast<Item_140535320&&>(tItem));
        else
        {
            const Gap_140535320 tGap = InsertGap(pWhere, 1);
            if (tGap.pFirst != tGap.pAssign)
                tGap.pFirst->MoveFrom(tItem);
            else
                new (static_cast<void*>(tGap.pAssign)) Item_140535320(static_cast<Item_140535320&&>(tItem));
        }
        return pData + nIndex;
    }
};
inline int Compare(const Item_140535320& a, const Item_140535320& b)
{
    const unsigned long long nRight = b.nSize;
    const unsigned long long nLeft = a.nSize;
    const unsigned long long nCommon = nRight >= nLeft ? nLeft : nRight;
    if (nCommon)
    {
        const int nOrder = memcmp(a.pData, b.pData, nCommon);
        if (nOrder)
            return nOrder;
    }
    return (int)nLeft - (int)nRight;
}
inline bool operator<(const Item_140535320& a, const Item_140535320& b) { return Compare(a, b) < 0; }

struct Inserted_140532E90
{
    Item_140535320* pItem;                  // 0x00
    bool bNew;                              // 0x08
    Inserted_140532E90(Item_140535320* p, bool b) : pItem(p), bNew(b) {}
};
struct Set_140532E90 : Vector_140535320
{
    Inserted_140532E90 Insert(Item_140535320&& tItem);
};

// 0x0000000140532E90
Inserted_140532E90 Set_140532E90::Insert(Item_140535320&& tItem)
{
    Item_140535320* pFirst = begin();
    Item_140535320* pLast = end();
    Item_140535320* const pEnd = pLast;
    while (pFirst != pLast)
    {

        if (*(pFirst + (pLast - pFirst) / 2) < tItem)
            pFirst = (pFirst + (pLast - pFirst) / 2) + 1;
        else
            pLast = (pFirst + (pLast - pFirst) / 2);
    }
    const long long nIndex = pFirst - pData;
    if (Hold5(pFirst == pEnd))
        Add(static_cast<Item_140535320&&>(tItem));
    else
    {
        if (!(tItem < *pFirst))
            return Inserted_140532E90(pFirst, false);
        const Gap_140535320 tGap = InsertGap(pFirst, 1);
        if (tGap.pFirst == tGap.pAssign)
            new (static_cast<void*>(tGap.pAssign)) Item_140535320(static_cast<Item_140535320&&>(tItem));
        else
            tGap.pFirst->MoveFrom(tItem);
    }
    return Inserted_140532E90(pData + nIndex, true);
}
