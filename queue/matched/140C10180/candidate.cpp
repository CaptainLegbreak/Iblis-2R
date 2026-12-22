// iblis: std:c++17
// opens a gap for some elements at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140C10180
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140C10180
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140C10180* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140C10180* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Name_140C10180
{
    void* a00[5];                           // 0x00
};
struct Text_140C10180
{
    void* a00[10];                          // 0x00
};
struct Object_140C05880
{
    void* a00[52];                          // 0x00

    Object_140C05880(const Object_140C05880& other);   // 0x0000000140C05880
};
struct View_140C10180
{
    const char* pData;                      // 0x00
    __int64 nSize;                          // 0x08
};
void sub_000000014005CDA0(Name_140C10180* pTo, const char* pFrom, __int64 nLength);   // 0x000000014005CDA0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140C02510(Text_140C10180* pTo, const Text_140C10180* pFrom);   // 0x0000000140C02510
// iblis: differs the same function, seen through the types this unit names
struct Maybe_140C10180
{
    Text_140C10180 tText;                           // 0x00
    bool bThere;                            // 0x50

    __forceinline Maybe_140C10180(const Maybe_140C10180& t) : bThere(t.bThere)
    {
        if (bThere)
            sub_0000000140C02510(&tText, &t.tText);
    }
};
struct Item_140C10180
{
    Name_140C10180 tName;                           // 0x00
    Maybe_140C10180 tMaybe;                         // 0x28
    __int64 n80;                            // 0x80
    Object_140C05880 tTail;                           // 0x88

};
Item_140C10180* sub_0000000140C103E0(Item_140C10180* pFirst, Item_140C10180* pLast, Item_140C10180* pTo);   // 0x0000000140C103E0
// iblis: differs the same function, seen through the types this unit names
void sub_0000000140C0D090(Item_140C10180* pTo, Item_140C10180* pFrom);   // 0x0000000140C0D090
void sub_00000001406AEC90(Item_140C10180* pFirst, Item_140C10180* pLast);   // 0x00000001406AEC90
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140C10180
{
    Item_140C10180* pFirst;                           // 0x00
    Item_140C10180* pAssign;                          // 0x08
    Item_140C10180* pLast;                            // 0x10
};

struct Vector_140C10180
{
    Item_140C10180* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140C10180* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140C10180*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140C10180**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140C10180* CopyRange(Item_140C10180* p, Item_140C10180* pEnd, Item_140C10180* pTo)
    {
        while (p != pEnd)
        {
            sub_000000014005CDA0(&pTo->tName, *reinterpret_cast<const char* const*>(p), reinterpret_cast<const __int64*>(p)[1]);
            new (&pTo->tMaybe) Maybe_140C10180(p->tMaybe);
            pTo->n80 = p->n80;
            new (&pTo->tTail) Object_140C05880(p->tTail);
            ++p;
            ++pTo;
        }
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140C10180* pFirst, Item_140C10180* pLast, Item_140C10180* pTo)
    {
        while (pLast != pFirst)
            sub_0000000140C0D090(--pTo, --pLast);
    }
    Gap_140C10180 InsertGap(Item_140C10180* pWhere, unsigned long long nCount);
};

// 0x0000000140C10180
Gap_140C10180 Vector_140C10180::InsertGap(Item_140C10180* pWhere, unsigned long long nCount)
{
    Gap_140C10180 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140C103E0(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Item_140C10180* const pNew = static_cast<Item_140C10180*>(Allocate(nNew * sizeof(Item_140C10180), 16));
        Item_140C10180* const pFirst = sub_0000000140C103E0(pData, pWhere, pNew);
        sub_0000000140C103E0(pWhere, pData + nOld, pFirst + nCount);
        sub_00000001406AEC90(pData, pData + nOld);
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
