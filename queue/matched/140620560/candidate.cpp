// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140620560
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140620560* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140620560* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Pool_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Object_140620560
{
    virtual void Destroy(unsigned int nFlags);
};
struct Item_140620560
{
    Object_140620560* pObject;                      // 0x00

    __forceinline Item_140620560(Item_140620560&& t) : pObject(t.Release()) {}
    __forceinline Object_140620560* Release() { Object_140620560* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140620560* pNew)
    {
        Object_140620560* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140620560*>((Pool_140620560**)((char*)&g_0000000141998D18))->Free(pOld);
        }
    }
    __forceinline Item_140620560& operator=(Item_140620560&& t) { Reset(t.Release()); return *this; }
};
void sub_00000001405F8A90(Item_140620560* pFirst, Item_140620560* pLast);   // 0x00000001405F8A90
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140620560
{
    Item_140620560* pFirst;                           // 0x00
    Item_140620560* pAssign;                          // 0x08
    Item_140620560* pLast;                            // 0x10
};

struct Vector_140620560
{
    Item_140620560* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140620560* const pMemory = sub_0000000140B3AC60();
        void* (*const pAllocate)(IMemory_140620560*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140620560**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140620560* CopyRange(Item_140620560* p, Item_140620560* pEnd, Item_140620560* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140620560(static_cast<Item_140620560&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140620560* const& pA, Item_140620560* const& pB, Item_140620560* const& pC)
    {
        Item_140620560* const pFirst = pA;
        Item_140620560* pLast = pB;
        Item_140620560* pTo = pC;
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140620560&&>(*--pLast);
    }
    Gap_140620560 InsertGap(Item_140620560* pWhere);
};

// 0x0000000140620560
Gap_140620560 Vector_140620560::InsertGap(Item_140620560* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140620560 tGap;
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
        Item_140620560* const pNew = static_cast<Item_140620560*>(Allocate(nNew * sizeof(Item_140620560), 16));
        Item_140620560* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140620560* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001405F8A90(pData, pData + nOld);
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
