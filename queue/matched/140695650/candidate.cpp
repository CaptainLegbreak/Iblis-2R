// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140695650
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140695650
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140695650* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140695650* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Shared_140695650
{
    void* pObject;                          // 0x00
    void* pCount;                           // 0x08

    __forceinline Shared_140695650() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_140695650(Shared_140695650&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
};
struct Item_140695650
{
    int n00;                                // 0x00
    Shared_140695650 tOwner;                        // 0x08
};
struct Handle_0000000140695430
{
    void* a00[3];                           // 0x00

    Handle_0000000140695430& operator=(Handle_0000000140695430&& other);   // 0x0000000140695430
};
void sub_00000001404C9920(Item_140695650* pFirst, Item_140695650* pLast);   // 0x00000001404C9920
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140695650
{
    Item_140695650* pFirst;                           // 0x00
    Item_140695650* pAssign;                          // 0x08
    Item_140695650* pLast;                            // 0x10
};

struct Vector_140695650
{
    Item_140695650* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140695650* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140695650*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140695650**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140695650* CopyRange(Item_140695650* p, Item_140695650* pEnd, Item_140695650* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140695650(static_cast<Item_140695650&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140695650* pFirst, Item_140695650* pLast, Item_140695650* pTo)
    {
        while (pLast != pFirst)
            *reinterpret_cast<Handle_0000000140695430*>(--pTo) = static_cast<Handle_0000000140695430&&>(*reinterpret_cast<Handle_0000000140695430*>(--pLast));
    }
    Gap_140695650 InsertGap(Item_140695650* pWhere);
};

// 0x0000000140695650
Gap_140695650 Vector_140695650::InsertGap(Item_140695650* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140695650 tGap;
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
        Item_140695650* const pNew = static_cast<Item_140695650*>(Allocate(nNew * sizeof(Item_140695650), 16));
        Item_140695650* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140695650* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001404C9920(pData, pData + nOld);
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
