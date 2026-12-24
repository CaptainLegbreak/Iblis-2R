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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the text is in the buffer
    char aBuffer[16];                       // 0x18
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Item_140767D40
{
    String_14007A040 tText;                 // 0x00

    __forceinline void MoveFrom(Item_140767D40& tOther) { tText.MoveFrom(tOther.tText); }
    __forceinline ~Item_140767D40()
    {
        if (tText.nCapacity >= 0)
        {
            void* const pMemory = tText.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct String_14005CCD0;
String_14005CCD0* sub_000000014005CF80(String_14005CCD0* pFirst, String_14005CCD0* pLast, String_14005CCD0* pDest);   // 0x000000014005CF80
// iblis: differs the function gives back the end of the copied range in rax, which is used here
struct Array_14005CE30;
void* sub_000000014005CE30(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CE30

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140767D40
{
    Item_140767D40* pFirst;                 // 0x00
    Item_140767D40* pAssign;                // 0x08
    Item_140767D40* pLast;                  // 0x10
};
struct Vector_140767D40
{
    Item_140767D40* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline Item_140767D40* CopyRange(Item_140767D40* const& p, Item_140767D40* pEnd, Item_140767D40* pTo)
    {
        return reinterpret_cast<Item_140767D40*>(sub_000000014005CF80(reinterpret_cast<String_14005CCD0*>(p), reinterpret_cast<String_14005CCD0*>(pEnd), reinterpret_cast<String_14005CCD0*>(pTo)));
    }
    static __forceinline void DestroyRange(Item_140767D40* p, Item_140767D40* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140767D40();
    }
    static __forceinline void MoveBackward(Item_140767D40* pFirst, Item_140767D40* pLast, Item_140767D40* pTo)
    {
        while (pLast != pFirst)
        {
            --pLast;
            --pTo;
            pTo->MoveFrom(*pLast);
        }
    }
    Gap_140767D40 InsertGap(Item_140767D40* pWhere, unsigned long long nCount);
};

// 0x0000000140767D40
Gap_140767D40 Vector_140767D40::InsertGap(Item_140767D40* pWhere, unsigned long long nCount)
{
    Gap_140767D40 tGap;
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
        Item_140767D40* const pNew = static_cast<Item_140767D40*>(sub_000000014005CE30(reinterpret_cast<Array_14005CE30*>(this), nSize));
        Item_140767D40* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140767D40* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        DestroyRange(pData, pData + nOld);
        if (!bNotOwned)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pAssign = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}
