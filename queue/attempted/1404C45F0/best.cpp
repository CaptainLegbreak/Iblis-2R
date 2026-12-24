// iblis: std:c++17
// puts an element into a sorted array, unless an equal one is there
#include <new>

template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);   // 0x00000001414E2DA0
struct IMemory_1404C6A80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1404C6A80
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1404C6A80* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1404C6A80* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_1404C6A80
{
    void* pData;                            // 0x00
    __int64 nSize;                          // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;
    void* a18[20];                          // 0x18

    Item_1404C6A80(Item_1404C6A80&& other);   // 0x000000014025D300
    void MoveFrom(Item_1404C6A80& tOther);   // 0x000000014007A040
    __forceinline ~Item_1404C6A80()
    {
        if (!bBorrowed)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404C6A80
{
    Item_1404C6A80* pFirst;                 // 0x00
    Item_1404C6A80* pAssign;                // 0x08
    Item_1404C6A80* pLast;                  // 0x10
};
struct Vector_1404C6D40
{
    void Reserve(unsigned long long);   // 0x00000001404C6D40
};
struct Vector_1404C6A80
{
    Item_1404C6A80* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_1404C6A80 InsertGap(Item_1404C6A80* pWhere, unsigned long long nWanted);   // 0x00000001404C6A80
    Item_1404C6A80* begin() { return pData; }
    Item_1404C6A80* end() { return pData + nSize; }
    __forceinline void Add(Item_1404C6A80&& tItem)
    {
        if (nSize == nCapacity)
            reinterpret_cast<Vector_1404C6D40*>(this)->Reserve(nCapacity + 1);
        new (static_cast<void*>(pData + nSize)) Item_1404C6A80(static_cast<Item_1404C6A80&&>(tItem));
        ++nSize;
    }
    __forceinline Item_1404C6A80* InsertAt(Item_1404C6A80* pWhere, Item_1404C6A80&& tItem)
    {
        const long long nIndex = pWhere - pData;
        if (pWhere == pData + nSize)
            Add(static_cast<Item_1404C6A80&&>(tItem));
        else
        {
            const Gap_1404C6A80 tGap = InsertGap(pWhere, 1);
            if (tGap.pFirst != tGap.pAssign)
                tGap.pFirst->MoveFrom(tItem);
            else
                new (static_cast<void*>(tGap.pAssign)) Item_1404C6A80(static_cast<Item_1404C6A80&&>(tItem));
        }
        return pData + nIndex;
    }
};
inline int Compare(const Item_1404C6A80& a, const Item_1404C6A80& b)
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
inline bool operator<(const Item_1404C6A80& a, const Item_1404C6A80& b) { return Compare(a, b) < 0; }

struct Inserted_1404C45F0
{
    Item_1404C6A80* pItem;                  // 0x00
    bool bNew;                              // 0x08
    Inserted_1404C45F0(Item_1404C6A80* p, bool b) : pItem(p), bNew(b) {}
};
struct Set_1404C45F0 : Vector_1404C6A80
{
    Inserted_1404C45F0 Insert(Item_1404C6A80&& tItem);
};

// 0x00000001404C45F0
Inserted_1404C45F0 Set_1404C45F0::Insert(Item_1404C6A80&& tItem)
{
    Item_1404C6A80* pFirst = begin();
    Item_1404C6A80* pLast = end();
    Item_1404C6A80* const pEnd = pLast;
    while (pFirst != pLast)
    {

        if (*(pFirst + (pLast - pFirst) / 2) < tItem)
            pFirst = (pFirst + (pLast - pFirst) / 2) + 1;
        else
            pLast = (pFirst + (pLast - pFirst) / 2);
    }
    const long long nIndex = pFirst - pData;
    if (Hold5(pFirst == pEnd))
        Add(static_cast<Item_1404C6A80&&>(tItem));
    else
    {
        if (!(tItem < *pFirst))
            return Inserted_1404C45F0(pFirst, false);
        const Gap_1404C6A80 tGap = InsertGap(pFirst, 1);
        if (tGap.pFirst == tGap.pAssign)
            new (static_cast<void*>(tGap.pAssign)) Item_1404C6A80(static_cast<Item_1404C6A80&&>(tItem));
        else
            tGap.pFirst->MoveFrom(tItem);
    }
    return Inserted_1404C45F0(pData + nIndex, true);
}
