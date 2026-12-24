// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_1408AFF10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_1408AFF10
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_1408AFF10* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_1408AFF10* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

struct Count_1408AFF10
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
struct Shared_1408AFF10
{
    void* pObject;                          // 0x00
    Count_1408AFF10* pCount;                        // 0x08

    __forceinline Shared_1408AFF10() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_1408AFF10(Shared_1408AFF10&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline ~Shared_1408AFF10()
    {
        struct W_p_0 { Count_1408AFF10* v; }; W_p_0 w_p; w_p.v = pCount; Count_1408AFF10*& p = w_p.v;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
                p->DeleteThis();
        }
    }
};
struct Item_1408AFF10
{
    __int64 n00;                            // 0x00
    Shared_1408AFF10 tOwner;                        // 0x08
};
void sub_00000001404C6250(Item_1408AFF10* pTo, Item_1408AFF10* pFrom);   // 0x00000001404C6250
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_1408AFF10
{
    Item_1408AFF10* pFirst;                           // 0x00
    Item_1408AFF10* pAssign;                          // 0x08
    Item_1408AFF10* pLast;                            // 0x10
};

struct Vector_1408AFF10
{
    Item_1408AFF10* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        struct W_pMemory_0 { IMemory_1408AFF10* v; }; W_pMemory_0 w_pMemory; w_pMemory.v = sub_0000000140B3AC60(); IMemory_1408AFF10*& pMemory = w_pMemory.v;
        void* (*const pAllocate)(IMemory_1408AFF10*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_1408AFF10**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_1408AFF10* p, Item_1408AFF10* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_1408AFF10();
    }
    static __forceinline Item_1408AFF10* CopyRange(Item_1408AFF10* p, Item_1408AFF10* pEnd, Item_1408AFF10* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1408AFF10(static_cast<Item_1408AFF10&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_1408AFF10* pFirst, Item_1408AFF10* pLast, Item_1408AFF10* pTo)
    {
        while (pLast != pFirst)
            sub_00000001404C6250(--pTo, --pLast);
    }
    Gap_1408AFF10 InsertGap(Item_1408AFF10* pWhere, unsigned long long nWanted);
};

// 0x00000001408AFF10
Gap_1408AFF10 Vector_1408AFF10::InsertGap(Item_1408AFF10* pWhere, unsigned long long nWanted)
{ Item_1408AFF10* c_pWhere = pWhere; Item_1408AFF10*& l_pWhere = c_pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_1408AFF10 tGap;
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
        Item_1408AFF10* const pNew = static_cast<Item_1408AFF10*>(Allocate(nNew * sizeof(Item_1408AFF10), 16));
        Item_1408AFF10* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_1408AFF10* const pAfter = pFirst + nCount;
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
