// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1404AF7A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1404AF7A0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct List_1404AF7A0
{
    void* pItems;                           // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nRoom : 63;          // 0x10
    unsigned long long bBorrowed : 1;

    void Assign(List_1404AF7A0* pOther);   // 0x00000001401A97E0
    __forceinline List_1404AF7A0() : pItems(nullptr), nCount(0), nRoom(0), bBorrowed(0) {}
    __forceinline List_1404AF7A0(List_1404AF7A0&& t) : List_1404AF7A0() { Assign(&t); }
    __forceinline ~List_1404AF7A0()
    {
        if (!bBorrowed)
        {
            void* const pOld = pItems;
            sub_0000000140B3AC60()->Free(pOld);
            pItems = nullptr;
        }
    }
    __forceinline List_1404AF7A0& operator=(List_1404AF7A0&& t)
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
struct String_14007A040
{
    void* a00[11];                          // 0x00

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Item_1404AF7A0
{
    String_14007A040 tPart;                 // 0x00
    List_1404AF7A0 tList;                           // 0x58

    __forceinline Item_1404AF7A0& operator=(Item_1404AF7A0&& t)
    {
        tPart.MoveFrom(t.tPart);
        tList = static_cast<List_1404AF7A0&&>(t.tList);
        return *this;
    }
};
void Element_1404B0140(Item_1404AF7A0* pTo, Item_1404AF7A0* pFrom);   // 0x00000001404B03C0
// iblis: differs the same function, seen through the types this unit names
void sub_00000001404B0140(Item_1404AF7A0* pFirst, Item_1404AF7A0* pLast);   // 0x00000001404B0140
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1404AF7A0
{
    Item_1404AF7A0* pFirst;                           // 0x00
    Item_1404AF7A0* pAssign;                          // 0x08
    Item_1404AF7A0* pLast;                            // 0x10
};

struct Vector_1404AF7A0
{
    Item_1404AF7A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1404AF7A0* CopyRange(Item_1404AF7A0* p, Item_1404AF7A0* pEnd, Item_1404AF7A0* pTo)
    {
        for (; p != pEnd; ++pTo, ++p)
            Element_1404B0140(pTo, p);
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1404AF7A0* pFirst, Item_1404AF7A0* pLast, Item_1404AF7A0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = static_cast<Item_1404AF7A0&&>(*--pLast);
    }
    Gap_1404AF7A0 InsertGap(Item_1404AF7A0* pWhere, unsigned long long nWanted);
};

// 0x00000001404AF7A0
Gap_1404AF7A0 Vector_1404AF7A0::InsertGap(Item_1404AF7A0* pWhere, unsigned long long nWanted)
{
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1404AF7A0 tGap;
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
        Item_1404AF7A0* const pNew = static_cast<Item_1404AF7A0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_1404AF7A0), 16));
        Item_1404AF7A0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1404AF7A0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001404B0140(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
