// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140690080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140690080
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140690080* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140690080* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Pool_140690080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the same global, seen through the types this unit names
struct Object_140690080
{
    virtual void Destroy(unsigned int nFlags);
};
struct Item_140690080
{
    Object_140690080* pObject;                      // 0x00

    __forceinline Item_140690080(Item_140690080&& t) : pObject(t.Release()) {}
    __forceinline Object_140690080* Release() { Object_140690080* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140690080* pNew)
    {
        Object_140690080* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140690080*>((Pool_140690080**)g_0000000141A87F18)->Free(pOld);
        }
    }
    __forceinline Item_140690080& operator=(Item_140690080&& t) { Reset(t.Release()); return *this; }
};
void sub_00000001406683D0(Item_140690080* pFirst, Item_140690080* pLast);   // 0x00000001406683D0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140690080
{
    Item_140690080* pFirst;                           // 0x00
    Item_140690080* pAssign;                          // 0x08
    Item_140690080* pLast;                            // 0x10
};

struct Vector_140690080
{
    Item_140690080* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        IMemory_140690080* const pMemory = sub_0000000140BB4BD0();
        void* (*const pAllocate)(IMemory_140690080*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140690080**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline Item_140690080* CopyRange(Item_140690080* p, Item_140690080* pEnd, Item_140690080* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140690080(static_cast<Item_140690080&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140690080* const& pA, Item_140690080* const& pB, Item_140690080* const& pC)
    {
        Item_140690080* const pFirst = pA;
        Item_140690080* pLast = pB;
        Item_140690080* pTo = pC;
        while (pLast != pFirst)
            *--pTo = static_cast<Item_140690080&&>(*--pLast);
    }
    Gap_140690080 InsertGap(Item_140690080* pWhere);
};

// 0x0000000140690080
Gap_140690080 Vector_140690080::InsertGap(Item_140690080* pWhere)
{
    unsigned long long nCount = 1;
    Gap_140690080 tGap;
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
        Item_140690080* const pNew = static_cast<Item_140690080*>(Allocate(nNew * sizeof(Item_140690080), 16));
        Item_140690080* const pFirst = CopyRange(pData, pWhere, pNew);
        Item_140690080* const pAfter = pFirst + nCount;
        CopyRange(pWhere, pData + nOld, pAfter);
        sub_00000001406683D0(pData, pData + nOld);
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
