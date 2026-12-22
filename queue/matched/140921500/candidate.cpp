// iblis: std:c++17
// opens a gap for one element at a place in the array, growing the storage when it is full
#include <new>
struct IMemory_140921500
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct MemoryTable_140921500
{
    void* pSlot0;
    void* (*pAllocate)(IMemory_140921500* pThis, unsigned long long nSize, unsigned long long nAlignment);
};
IMemory_140921500* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names

struct Count_140921500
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
struct Shared_140921500
{
    void* pObject;                          // 0x00
    Count_140921500* pCount;                        // 0x08

    __forceinline Shared_140921500() : pObject(nullptr), pCount(nullptr) {}
    __forceinline Shared_140921500(Shared_140921500&& t) : pObject(t.pObject), pCount(t.pCount) { t.pObject = nullptr; t.pCount = nullptr; }
    __forceinline ~Shared_140921500()
    {
        struct W_p_0 { Count_140921500* v; }; W_p_0 w_p; w_p.v = pCount; Count_140921500*& p = w_p.v;
        if (p && _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nUses), -1) == 1)
        {
            p->Destroy();
            if (_InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&p->nWeaks), -1) == 1)
                p->DeleteThis();
        }
    }
};
struct Item_140921500
{
    __int64 n00;                            // 0x00
    Shared_140921500 tOwner;                        // 0x08
};
void sub_0000000140534AF0(Item_140921500* pTo, Item_140921500* pFrom);   // 0x0000000140534AF0
// iblis: differs the same function, seen through the types this unit names

// Where new elements go: [pFirst, pAssign) holds old elements to assign over, [pAssign, pLast) is raw memory.
struct Gap_140921500
{
    Item_140921500* pFirst;                           // 0x00
    Item_140921500* pAssign;                          // 0x08
    Item_140921500* pLast;                            // 0x10
};

struct Vector_140921500
{
    Item_140921500* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    static __forceinline void* Allocate(unsigned long long nBytes, unsigned long long nAlignment)
    {
        struct W_pMemory_0 { IMemory_140921500* v; }; W_pMemory_0 w_pMemory; w_pMemory.v = sub_0000000140BB4BD0(); IMemory_140921500*& pMemory = w_pMemory.v;
        void* (*const pAllocate)(IMemory_140921500*, unsigned long long, unsigned long long) = (*reinterpret_cast<MemoryTable_140921500**>(pMemory))->pAllocate;
        return pAllocate(pMemory, nBytes, nAlignment);
    }
    static __forceinline void DestroyRange(Item_140921500* p, Item_140921500* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~Item_140921500();
    }
    static __forceinline Item_140921500* CopyRange(Item_140921500* p, Item_140921500* pEnd, Item_140921500* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140921500(static_cast<Item_140921500&&>(*p));
        return pTo;
    }
    static __forceinline void MoveBackward(Item_140921500* pFirst, Item_140921500* pLast, Item_140921500* pTo)
    {
        while (pLast != pFirst)
            sub_0000000140534AF0(--pTo, --pLast);
    }
    Gap_140921500 InsertGap(Item_140921500* pWhere, unsigned long long nWanted);
};

// 0x0000000140921500
Gap_140921500 Vector_140921500::InsertGap(Item_140921500* pWhere, unsigned long long nWanted)
{ Item_140921500* c_pWhere = pWhere; Item_140921500*& l_pWhere = c_pWhere;
    unsigned long long nCount = 1;
    if (nWanted != nCount)
        __assume(0);   // every caller asks for one
    Gap_140921500 tGap;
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
        Item_140921500* const pNew = static_cast<Item_140921500*>(Allocate(nNew * sizeof(Item_140921500), 16));
        Item_140921500* const pFirst = CopyRange(pData, l_pWhere, pNew);
        Item_140921500* const pAfter = pFirst + nCount;
        CopyRange(l_pWhere, pData + nOld, pAfter);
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
        tGap.pLast = pAfter;
    }
    return tGap;
}
