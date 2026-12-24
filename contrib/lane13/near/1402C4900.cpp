// Assignment of a growable array of ints: copies over the existing elements, constructs the rest in place, or takes a
// new block sized to the source when the capacity is short.
#include <new>
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
__declspec(noalias) IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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

template <typename T> inline T* Allocate_1402C4900(unsigned long long nCount)
{
    AllocatorObject_00000001401F0BC0* pAllocator = (AllocatorObject_00000001401F0BC0*)sub_0000000140B3AC60();
    AllocateFn_00000001401F0BC0 pfnAllocate = pAllocator->pTable->pfnAllocate;
    return (T*)pfnAllocate(pAllocator, nCount * sizeof(T), 16);
}

template <typename T> inline T* Copy_1402C4900(const T* pFirst, const T* pLast, T* pDest)
{
    unsigned long long nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount * sizeof(T));
    return pDest + nCount;
}

template <typename T> inline T* UninitializedCopy_1402C4900(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

struct Array_1402C4900
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x00000001402C4900
Array_1402C4900* sub_00000001402C4900(Array_1402C4900* pThis, const Array_1402C4900* pOther)
{
    if (pThis == pOther)
        return pThis;
    unsigned long long nNew = pOther->nCount;
    if (nNew <= pThis->nCount)
    {
        Copy_1402C4900(pOther->pData, pOther->pData + nNew, pThis->pData);
        pThis->nCount = pOther->nCount;
        return pThis;
    }
    if (nNew <= pThis->nCapacity)
    {
        int* pEnd = Copy_1402C4900(pOther->pData, pOther->pData + pThis->nCount, pThis->pData);
        UninitializedCopy_1402C4900(pOther->pData + pThis->nCount, pOther->pData + pOther->nCount, pEnd);
        pThis->nCount = pOther->nCount;
        return pThis;
    }
    if (!pThis->bNotOwned)
    {
        int* pOld = pThis->pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
    pThis->pData = nullptr;
    int* pNew = Allocate_1402C4900<int>(nNew);
    UninitializedCopy_1402C4900(pOther->pData, pOther->pData + pOther->nCount, pNew);
    pThis->nCount = pOther->nCount;
    pThis->nCapacity = pOther->nCount;
    pThis->bNotOwned = 0;
    pThis->pData = pNew;
    return pThis;
}
