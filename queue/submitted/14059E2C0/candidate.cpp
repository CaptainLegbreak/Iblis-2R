// Grows an array of 40-byte elements (a shared reference, two qwords and two ints) to hold at least nRequired (by half again, at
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

struct SharedPtr_14059E2C0
{
    void* pObject;                  // 0x00
    RefCount_1407C6840* pRep;       // 0x08

    SharedPtr_14059E2C0(SharedPtr_14059E2C0&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_14059E2C0()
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

struct Element_14059E2C0
{
    SharedPtr_14059E2C0 tShared;    // 0x00
    unsigned long long nValue10;    // 0x10
    unsigned long long nValue18;    // 0x18
    int nValue20;                   // 0x20
    int nValue24;                   // 0x24
};

template <typename T> inline void DestroyRange_14059E2C0(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

struct Array_14059E2C0
{
    Element_14059E2C0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014059E2C0
void sub_000000014059E2C0(Array_14059E2C0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_14059E2C0* pNew = (Element_14059E2C0*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_14059E2C0), 16);
    Element_14059E2C0* pOut = pNew;
    for (Element_14059E2C0* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_14059E2C0(static_cast<Element_14059E2C0&&>(*pIt));
    DestroyRange_14059E2C0(pThis->pData, pThis->pData + pThis->nCount);
    if (!pThis->bNotOwned)
    {
        Element_14059E2C0* pOld = pThis->pData;
        ((Allocator_0000000140235910*)sub_0000000140BB4BD0())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
