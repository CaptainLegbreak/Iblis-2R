// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1408B0730
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408B0730
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408B0730* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408B0730* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_1408B0730
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    int nUses;                              // 0x08
    int nWeaks;                             // 0x0C
};
extern "C" long _InterlockedExchangeAdd(volatile long*, long);
#pragma intrinsic(_InterlockedExchangeAdd)
struct Shared_1408B0730
{
    void* pObject;                          // 0x00
    Count_1408B0730* pCount;                        // 0x08

    __forceinline Shared_1408B0730() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1408B0730(Shared_1408B0730&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline ~Shared_1408B0730()
    {
        struct W_p_0 { Count_1408B0730* v; }; W_p_0 w_p; w_p.v = pCount; Count_1408B0730*& p = w_p.v;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
                p->DeleteThis();
        }
    }
};
struct Item_1408B0730
{
    int n00;                                // 0x00
    Shared_1408B0730 tOwner;                        // 0x08
};
struct Handle_0000000140695430
{
    void* a00[3];                           // 0x00

    Handle_0000000140695430& operator=(Handle_0000000140695430&& other);   // 0x0000000140695430
};

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408B0730
{
    Item_1408B0730* pFirst;                           // 0x00
    Item_1408B0730* pAssign;                          // 0x08
    Item_1408B0730* pLast;                            // 0x10
};

struct Vector_1408B0730
{
    Item_1408B0730* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        struct W_pMemory_0 { IMemory_1408B0730* v; }; W_pMemory_0 w_pMemory; w_pMemory.v = sub_0000000140B3AC60(); IMemory_1408B0730*& pMemory = w_pMemory.v;
        void* (*const pAllocate)(IMemory_1408B0730*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408B0730**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1408B0730* p, Item_1408B0730* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408B0730();
    }
    static __forceinline Item_1408B0730* CopyRange(Item_1408B0730* p, Item_1408B0730* pEnd, Item_1408B0730* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408B0730(static_cast<Item_1408B0730&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1408B0730* pFirst, Item_1408B0730* pLast, Item_1408B0730* pTo)
    {
        while (pLast != pFirst)
            *reinterpret_cast<Handle_0000000140695430*>(--pTo) = static_cast<Handle_0000000140695430&&>(*reinterpret_cast<Handle_0000000140695430*>(--pLast));
    }
    Gap_1408B0730 InsertGap(Item_1408B0730* pWhere, unsigned long long nWanted);
};

// 0x00000001408B0730
Gap_1408B0730 Vector_1408B0730::InsertGap(Item_1408B0730* pWhere, unsigned long long nWanted)
{ Item_1408B0730* c_pWhere = pWhere; Item_1408B0730*& l_pWhere = c_pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1408B0730 tGap;
    const unsigned long long nIndex = l_pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            CopyRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(l_pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = l_pWhere;
            tGap.pAssign = l_pWhere + nCount;
            tGap.pLast = l_pWhere + nCount;
        }
        else
        {
            CopyRange(l_pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = l_pWhere;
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
        Item_1408B0730* const pNew = static_cast<Item_1408B0730*>(Allocate(nNew * sizeof(Item_1408B0730), 16));
        Item_1408B0730* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_1408B0730* const pAfter = pFirst + nCount;
        CopyRange(l_pWhere, pData + nOld, pAfter);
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
        tGap.pLast = pAfter;
    }
    return tGap;
}
