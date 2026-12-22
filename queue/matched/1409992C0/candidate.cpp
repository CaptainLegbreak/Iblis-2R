// Opens a gap for one element at a place in the array, growing the storage when it is full.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Item_1409992C0
{
    void* p00;                              // 0x00
    unsigned short n08;                     // 0x08

    __forceinline Item_1409992C0& operator=(const Item_1409992C0& t)
    {
        p00 = t.p00;
        n08 = t.n08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1409992C0
{
    Item_1409992C0* pFirst;                 // 0x00
    Item_1409992C0* pAssign;                // 0x08
    Item_1409992C0* pLast;                  // 0x10
};

struct GrowArray_1409994F0;
void* sub_00000001409994F0(GrowArray_1409994F0* pThis, unsigned long long nRequired);   // 0x00000001409994F0

struct Vector_1409992C0
{
    Item_1409992C0* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1409992C0* CopyRange(Item_1409992C0* p, Item_1409992C0* pEnd, Item_1409992C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_1409992C0* CopyTail(Item_1409992C0* const& pIn, Item_1409992C0* pEnd, Item_1409992C0* pTo)
    {
        Item_1409992C0* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_1409992C0& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1409992C0* pFirst, Item_1409992C0* pLast, Item_1409992C0* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1409992C0 InsertGap(Item_1409992C0* pWhere);
};

// 0x00000001409992C0
Gap_1409992C0 Vector_1409992C0::InsertGap(Item_1409992C0* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1409992C0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    if (nSize <= nCapacity)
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
        Item_1409992C0* const pNew = static_cast<Item_1409992C0*>(sub_00000001409994F0(reinterpret_cast<GrowArray_1409994F0*>(this), nSize));
        Item_1409992C0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1409992C0* const pAfter = pFirst + nCount;
        CopyTail(pWhere, pData + nOld, pAfter);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
