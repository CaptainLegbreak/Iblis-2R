// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the text is in the buffer
    char aBuffer[16];                       // 0x18
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct Item_1407D8E60
{
    String_140088E90 tText;                 // 0x00

    __forceinline void MoveFrom(Item_1407D8E60& tOther) { tText.MoveFrom(tOther.tText); }
    __forceinline ~Item_1407D8E60()
    {
        if (tText.nCapacity >= 0)
        {
            void* const pMemory = tText.pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct String_14005CCC0;
String_14005CCC0* sub_000000014005CFA0(String_14005CCC0* pFirst, String_14005CCC0* pLast, String_14005CCC0* pDest);   // 0x000000014005CFA0
// iblis: differs the function gives back the end of the copied range in rax, which is used here
struct Array_14005CE20;
void* sub_000000014005CE20(Array_14005CE20* pArray, unsigned long long nRequired);   // 0x000000014005CE20

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1407D8E60
{
    Item_1407D8E60* pFirst;                 // 0x00
    Item_1407D8E60* pAssign;                // 0x08
    Item_1407D8E60* pLast;                  // 0x10
};
struct Vector_1407D8E60
{
    Item_1407D8E60* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_1407D8E60* CopyRange(Item_1407D8E60* const& p, Item_1407D8E60* pEnd, Item_1407D8E60* pTo)
    {
        return reinterpret_cast<Item_1407D8E60*>(sub_000000014005CFA0(reinterpret_cast<String_14005CCC0*>(p), reinterpret_cast<String_14005CCC0*>(pEnd), reinterpret_cast<String_14005CCC0*>(pTo)));
    }
    static __forceinline void DestroyRange(Item_1407D8E60* p, Item_1407D8E60* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1407D8E60();
    }
    static __forceinline void MoveBackward(Item_1407D8E60* pFirst, Item_1407D8E60* pLast, Item_1407D8E60* pTo)
    {
        while (pLast != pFirst)
        {
            --pLast;
            --pTo;
            pTo->MoveFrom(*pLast);
        }
    }
    Gap_1407D8E60 InsertGap(Item_1407D8E60* pWhere, unsigned long long nCount);
};

// 0x00000001407D8E60
Gap_1407D8E60 Vector_1407D8E60::InsertGap(Item_1407D8E60* pWhere, unsigned long long nCount)
{
    Gap_1407D8E60 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    if (nSize <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pAssign = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
            tGap.pFirst = pWhere;
        }
        else
        {
            CopyRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pAssign = pData + nOld;
            tGap.pLast = pData + (nCount + nIndex);
        }
    }
    else
    {
        Item_1407D8E60* const pNew = static_cast<Item_1407D8E60*>(sub_000000014005CE20(reinterpret_cast<Array_14005CE20*>(this), nSize));
        Item_1407D8E60* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1407D8E60* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}
