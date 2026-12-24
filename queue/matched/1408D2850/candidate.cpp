// Opens a gap for one element at a place in the array, growing the storage when it is full.
struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Item_1408D2850
{
    int n00;                                // 0x00
    void* p08;                              // 0x08

    __forceinline Item_1408D2850& operator=(const Item_1408D2850& t)
    {
        n00 = t.n00;
        p08 = t.p08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408D2850
{
    Item_1408D2850* pFirst;                 // 0x00
    Item_1408D2850* pAssign;                // 0x08
    Item_1408D2850* pLast;                  // 0x10
};

struct Array_00000001408D2C50;
void* sub_00000001408D2C50(Array_00000001408D2C50* pThis, unsigned long long nRequired);   // 0x00000001408D2C50

struct Vector_1408D2850
{
    Item_1408D2850* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1408D2850* CopyRange(Item_1408D2850* p, Item_1408D2850* pEnd, Item_1408D2850* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_1408D2850* CopyTail(Item_1408D2850* const& pIn, Item_1408D2850* pEnd, Item_1408D2850* pTo)
    {
        Item_1408D2850* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_1408D2850& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1408D2850* pFirst, Item_1408D2850* pLast, Item_1408D2850* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_1408D2850 InsertGap(Item_1408D2850* pWhere);
};

// 0x00000001408D2850
Gap_1408D2850 Vector_1408D2850::InsertGap(Item_1408D2850* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1408D2850 tGap;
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
        Item_1408D2850* const pNew = static_cast<Item_1408D2850*>(sub_00000001408D2C50(reinterpret_cast<Array_00000001408D2C50*>(this), nSize));
        Item_1408D2850* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1408D2850* const pAfter = pFirst + nCount;
        CopyTail(pWhere, pData + nOld, pAfter);
        if (!bNotOwned)
        {
            g_0000000141E36910->Free(pData);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
