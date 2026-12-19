// push_back for an array of counted references: grows by half when full (moving the references across and
// releasing the old slots), then appends a new reference, taking care when the value lives inside the array.
#include <intrin.h>

struct IAllocator_415AEB00;
struct AllocatorVtbl_14059E140
{
    void* pSlot0;
    void* (*Allocate)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlign);
    void* pSlot2;
    void* pSlot3;
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00 { AllocatorVtbl_14059E140* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2Inner14059BF10Strc;
void sub_000000014059BF10(D2Inner14059BF10Strc** ppInner);   // 0x000000014059BF10

struct Counted_14059E140
{
    char unk0x000[0xE38];
    long volatile nRefCount;            // 0xE38
};

struct RefArray_14059E140
{
    Counted_14059E140** pData;          // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            Counted_14059E140** pNew = (Counted_14059E140**)pAllocator->pVtbl->Allocate(pAllocator, nNew * 8, 0x10);
            Counted_14059E140** pDest = pNew;
            for (Counted_14059E140** pSrc = pData, **pEnd = pData + nCount; pSrc != pEnd; ++pSrc, ++pDest)
            {
                *pDest = *pSrc;
                *pSrc = 0;
            }
            for (Counted_14059E140** pSrc = pData, **pEnd = pData + nCount; pSrc != pEnd; ++pSrc)
                sub_000000014059BF10((D2Inner14059BF10Strc**)pSrc);
            if (!bNotOwned)
            {
                Counted_14059E140** pOld = pData;
                IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
                pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
            }
            bNotOwned = 0;
            pData = pNew;
        }
    }
};

static __forceinline void CopyRef_14059E140(Counted_14059E140** pSlot, Counted_14059E140* p)
{
    *pSlot = p;
    if (p)
        _InterlockedExchangeAdd(&p->nRefCount, 1);
}

// 0x000000014059E140
void sub_000000014059E140(RefArray_14059E140* pThis, Counted_14059E140** pValue)
{
    unsigned long long nIndex = pValue - pThis->pData;
    if (pThis->nCount == pThis->nCapacity)
        pThis->Reserve(pThis->nCapacity + 1);
    Counted_14059E140** pSlot = pThis->pData + pThis->nCount;
    if (nIndex < pThis->nCount)
        CopyRef_14059E140(pSlot, pThis->pData[nIndex]);
    else
        CopyRef_14059E140(pSlot, *pValue);
    ++pThis->nCount;
}
