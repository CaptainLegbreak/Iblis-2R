// Opens a gap for one element at a place in the array, growing the storage when it is full.
struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141F25B80;   // 0x0000000141F25B80

struct Item_140944180
{
    int n00;                                // 0x00
    void* p08;                              // 0x08

    __forceinline Item_140944180& operator=(const Item_140944180& t)
    {
        n00 = t.n00;
        p08 = t.p08;
        return *this;
    }
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140944180
{
    Item_140944180* pFirst;                 // 0x00
    Item_140944180* pAssign;                // 0x08
    Item_140944180* pLast;                  // 0x10
};

struct Array_0000000140944580;
void* sub_0000000140944580(Array_0000000140944580* pThis, unsigned long long nRequired);   // 0x0000000140944580

struct Vector_140944180
{
    Item_140944180* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140944180* CopyRange(Item_140944180* p, Item_140944180* pEnd, Item_140944180* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            *pTo = *p;
        return pTo;
    }
    static __forceinline Item_140944180* CopyTail(Item_140944180* const& pIn, Item_140944180* pEnd, Item_140944180* pTo)
    {
        Item_140944180* p = pIn;
        for (; p != pEnd; ++p) 
        {
            const Item_140944180& t = *p;
            *pTo = t;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140944180* pFirst, Item_140944180* pLast, Item_140944180* pTo)
    {
        while (pLast != pFirst)
            *--pTo = *--pLast;
    }
    Gap_140944180 InsertGap(Item_140944180* pWhere);
};

// 0x0000000140944180
Gap_140944180 Vector_140944180::InsertGap(Item_140944180* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140944180 tGap;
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
        Item_140944180* const pNew = static_cast<Item_140944180*>(sub_0000000140944580(reinterpret_cast<Array_0000000140944580*>(this), nSize));
        Item_140944180* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140944180* const pAfter = pFirst + nCount;
        CopyTail(pWhere, pData + nOld, pAfter);
        if (!bNotOwned)
        {
            g_0000000141F25B80->Free(pData);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pAfter;
    }
    return tGap;
}
