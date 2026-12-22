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

struct Item_1408D7A60
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08

    __forceinline Item_1408D7A60& operator=(const Item_1408D7A60& t)
    {
        p00 = t.p00;
        p08 = t.p08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408D7A60
{
    Item_1408D7A60* pFirst;                 // 0x00
    Item_1408D7A60* pAssign;                // 0x08
    Item_1408D7A60* pLast;                  // 0x10
};

struct Array_140086020;
void* sub_0000000140086020(Array_140086020* pThis, unsigned long long nRequired);   // 0x0000000140086020

struct Vector_1408D7A60
{
    Item_1408D7A60* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1408D7A60* CopyRange(Item_1408D7A60* p, Item_1408D7A60* pEnd, Item_1408D7A60* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_1408D7A60* CopyTail(Item_1408D7A60* const& pIn, Item_1408D7A60* pEnd, Item_1408D7A60* pTo)
    {
        Item_1408D7A60* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_1408D7A60& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1408D7A60* pFirst, Item_1408D7A60* pLast, Item_1408D7A60* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1408D7A60 InsertGap(Item_1408D7A60* pWhere);
};

// 0x00000001408D7A60
Gap_1408D7A60 Vector_1408D7A60::InsertGap(Item_1408D7A60* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1408D7A60 tGap;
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
        Item_1408D7A60* const pNew = static_cast<Item_1408D7A60*>(sub_0000000140086020(reinterpret_cast<Array_140086020*>(this), nSize));
        Item_1408D7A60* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1408D7A60* const pAfter = pFirst + nCount;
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
