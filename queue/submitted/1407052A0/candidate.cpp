// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1407052A0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1407052A0
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1407052A0* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1407052A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Shared_1407052A0
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_1407052A0() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1407052A0(Shared_1407052A0&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
};
struct Item_1407052A0
{
    int n00;                                // 0x00
    Shared_1407052A0 tOwner;                        // 0x08
};
struct Handle_0000000140705080
{
    void* a00[3];                           // 0x00

    Handle_0000000140705080& operator=(Handle_0000000140705080&& other);   // 0x0000000140705080
};
void sub_00000001405381C0(Item_1407052A0* pFirst, Item_1407052A0* pLast);   // 0x00000001405381C0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1407052A0
{
    Item_1407052A0* pFirst;                           // 0x00
    Item_1407052A0* pAssign;                          // 0x08
    Item_1407052A0* pLast;                            // 0x10
};

struct Vector_1407052A0
{
    Item_1407052A0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_1407052A0* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_1407052A0*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1407052A0**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_1407052A0* CopyRange(Item_1407052A0* p, Item_1407052A0* pEnd, Item_1407052A0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1407052A0(static_cast<Item_1407052A0&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1407052A0* pFirst, Item_1407052A0* pLast, Item_1407052A0* pTo)
    {
        while (pLast != pFirst)
            *reinterpret_cast<Handle_0000000140705080*>(--pTo) = static_cast<Handle_0000000140705080&&>(*reinterpret_cast<Handle_0000000140705080*>(--pLast));
    }
    Gap_1407052A0 InsertGap(Item_1407052A0* pWhere);
};

// 0x00000001407052A0
Gap_1407052A0 Vector_1407052A0::InsertGap(Item_1407052A0* pWhere)
{
    unsigned long long nCount = 1;
    Gap_1407052A0 tGap;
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
        Item_1407052A0* const pNew = static_cast<Item_1407052A0*>(Allocate(nNew * sizeof(Item_1407052A0), 16));
        Item_1407052A0* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_1407052A0* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001405381C0(pData, pData + nOld);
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
