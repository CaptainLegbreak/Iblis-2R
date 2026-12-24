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
__declspec(noalias) IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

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

template <typename T> inline T* Allocate_14030D810(unsigned long long nCount)
{
    AllocatorObject_0000000140235910* pAllocator = (AllocatorObject_0000000140235910*)sub_0000000140BB4BD0();
    AllocateFn_0000000140235910 pfnAllocate = pAllocator->pTable->pfnAllocate;
    return (T*)pfnAllocate(pAllocator, nCount * sizeof(T), 16);
}

template <typename T> inline T* Copy_14030D810(const T* pFirst, const T* pLast, T* pDest)
{
    unsigned long long nCount = pLast - pFirst;
    memcpy(pDest, pFirst, nCount * sizeof(T));
    return pDest + nCount;
}

template <typename T> inline T* UninitializedCopy_14030D810(const T* pFirst, const T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) T(*pFirst);
    return pDest;
}

struct Array_14030D810
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014030D810
Array_14030D810* sub_000000014030D810(Array_14030D810* pThis, const Array_14030D810* pOther)
{
    if (pThis == pOther)
        return pThis;
    unsigned long long nNew = pOther->nCount;
    if (nNew <= pThis->nCount)
    {
        Copy_14030D810(pOther->pData, pOther->pData + nNew, pThis->pData);
        pThis->nCount = pOther->nCount;
        return pThis;
    }
    if (nNew <= pThis->nCapacity)
    {
        int* pEnd = Copy_14030D810(pOther->pData, pOther->pData + pThis->nCount, pThis->pData);
        UninitializedCopy_14030D810(pOther->pData + pThis->nCount, pOther->pData + pOther->nCount, pEnd);
        pThis->nCount = pOther->nCount;
        return pThis;
    }
    if (!pThis->bNotOwned)
    {
        int* pOld = pThis->pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pThis->pData = nullptr;
    int* pNew = Allocate_14030D810<int>(nNew);
    UninitializedCopy_14030D810(pOther->pData, pOther->pData + pOther->nCount, pNew);
    pThis->nCount = pOther->nCount;
    pThis->nCapacity = pOther->nCount;
    pThis->bNotOwned = 0;
    pThis->pData = pNew;
    return pThis;
}
