// Grows an array of 24-byte elements (a value and a shared reference) to hold at least nRequired (by half again, at
// least to nRequired): moves the elements into the new block, destroys the old ones, frees the old block when the
// array owned it and marks the new block owned.
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Allocator_00000001401F0BC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct AllocatorObject_00000001401F0BC0;
typedef void* (*AllocateFn_00000001401F0BC0)(AllocatorObject_00000001401F0BC0* pThis, unsigned long long nSize, unsigned long long nAlignment);
struct AllocatorTable_00000001401F0BC0
{
    void* pSlot0;
    AllocateFn_00000001401F0BC0 pfnAllocate;   // 0x08
};
struct AllocatorObject_00000001401F0BC0
{
    AllocatorTable_00000001401F0BC0* pTable;
};

struct RefCount_140755AD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1408B0260
{
    void* pObject;                  // 0x00
    RefCount_140755AD0* pRep;       // 0x08

    SharedPtr_1408B0260(SharedPtr_1408B0260&& tOther) : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
    ~SharedPtr_1408B0260()
    {
        RefCount_140755AD0* pRep = this->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

struct Element_1408B0260
{
    void* pValue;                   // 0x00
    SharedPtr_1408B0260 tShared;    // 0x08
};

template <typename T> inline void DestroyRange_1408B0260(T* pFirst, T* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~T();
}

struct Array_1408B0260
{
    Element_1408B0260* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001408B0260
void sub_00000001408B0260(Array_1408B0260* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = (pThis->nCapacity >> 1) + pThis->nCapacity;
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    AllocatorObject_00000001401F0BC0* pAllocator = (AllocatorObject_00000001401F0BC0*)sub_0000000140B3AC60();
    AllocateFn_00000001401F0BC0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    Element_1408B0260* pNew = (Element_1408B0260*)pfnAllocate(pAllocator, nCapacity * sizeof(Element_1408B0260), 16);
    Element_1408B0260* pOut = pNew;
    for (Element_1408B0260* pIt = pThis->pData, *pEnd = pThis->pData + pThis->nCount; pIt != pEnd; ++pIt, ++pOut)
        new (pOut) Element_1408B0260(static_cast<Element_1408B0260&&>(*pIt));
    DestroyRange_1408B0260(pThis->pData, pThis->pData + pThis->nCount);
    if (!pThis->bNotOwned)
    {
        Element_1408B0260* pOld = pThis->pData;
        ((Allocator_00000001401F0BC0*)sub_0000000140B3AC60())->Free(pOld);
    }
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
