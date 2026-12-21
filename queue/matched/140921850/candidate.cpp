// Grows an array of 24-byte elements (a value and a shared reference) to hold at least nRequired (by half again, at
// least to nRequired): moves the elements into the new block, destroys the old ones, frees the old block when the
// array owned it and marks the new block owned.
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Allocator_0000000140235910
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_0000000140235910;
typedef void* (*AllocateFn_0000000140235910)(AllocatorObject_0000000140235910* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_0000000140235910
{
    void* pSlot0;
    AllocateFn_0000000140235910 pfnAllocate;   // 0x08
};
struct AllocatorObject_0000000140235910
{
    AllocatorTable_0000000140235910* pTable;
};

struct RefCount_1407C6840
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140921850
{
    void* pObject;                  // 0x00
    RefCount_1407C6840* pRep;       // 0x08

    SharedPtr_140921850(SharedPtr_140921850&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_140921850()
    {
        RefCount_1407C6840* pRep = this->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

struct Element_140921850
{
    void* pValue;                   // 0x00
    SharedPtr_140921850 tShared;    // 0x08
};

template <typename T> inline void DestroyRange_140921850(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

struct Array_140921850
{
    Element_140921850* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x0000000140921850
void sub_0000000140921850(Array_140921850* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_140921850* pNew = (Element_140921850*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_140921850), 16);
    Element_140921850* pOut = pNew;
    for (Element_140921850* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_140921850(static_cast<Element_140921850&&>(*pIt));
    DestroyRange_140921850(pThis->pData, pThis->pData + pThis->nCount);
    if (!pThis->bNotOwned)
    {
        Element_140921850* pOld = pThis->pData;
        ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
