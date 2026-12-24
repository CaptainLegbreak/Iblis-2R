// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140CDAAF0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_140CDAAF0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Item_140CDAAF0
{
    int n00;                                // 0x00
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140CDAAF0
{
    Item_140CDAAF0* pFirst;                           // 0x00
    Item_140CDAAF0* pAssign;                          // 0x08
    Item_140CDAAF0* pLast;                            // 0x10
};

struct Vector_140CDAAF0
{
    Item_140CDAAF0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140CDAAF0* CopyRange(Item_140CDAAF0* p, Item_140CDAAF0* pEnd, Item_140CDAAF0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140CDAAF0* pFirst, Item_140CDAAF0* pLast, Item_140CDAAF0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140CDAAF0 InsertGap(Item_140CDAAF0* pWhere, unsigned long long nCount);
};

// 0x0000000140CDAAF0
Gap_140CDAAF0 Vector_140CDAAF0::InsertGap(Item_140CDAAF0* pWhere, unsigned long long nCount)
{
    Gap_140CDAAF0 tGap;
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
        Item_140CDAAF0* const pNew = static_cast<Item_140CDAAF0*>(sub_0000000140B3AC60()->Allocate(nNew * sizeof(Item_140CDAAF0), 16));
        Item_140CDAAF0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140CDAAF0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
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
// attempt 2
