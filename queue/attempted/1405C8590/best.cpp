#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;

struct IAllocator_415AEB00;
struct IAllocatorVtbl_1405C8590
{
    void* pDestroy;
    void* (*Allocate)(IAllocator_415AEB00* pThis, size_t nSize, size_t nAlignment);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1405C8590* pVtbl;
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pair_1405C8590
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

// An array that keeps up to four entries in place; the top bit of the capacity marks the inline buffer.
struct SmallArray_1405C8590
{
    Pair_1405C8590* pData;                  // 0x00
    size_t nSize;                           // 0x08
    size_t nCapacity;                       // 0x10
    Pair_1405C8590 aInline[4];              // 0x18

    SmallArray_1405C8590(const SmallArray_1405C8590& other)
        : pData(aInline), nSize(0), nCapacity(0x8000000000000004ull)
    {
        const Pair_1405C8590* pBegin = other.pData;
        const Pair_1405C8590* pEnd = pBegin + other.nSize;
        size_t nCount = pEnd - pBegin;
        if (nCount)
        {
            if (nCount > 4)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
                pData = (Pair_1405C8590*)pAllocator->pVtbl->Allocate(pAllocator, nCount * sizeof(Pair_1405C8590), 16);
                nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            long long nDelta = (char*)pData - (char*)pBegin;
            for (; pBegin != pEnd; ++pBegin)
                *(Pair_1405C8590*)((char*)pBegin + nDelta) = *pBegin;
            nSize = nCount;
        }
    }
};

struct RefCount_1405C8590
{
    virtual void Destroy();
    long volatile nUses;
    long volatile nWeaks;
};

struct WeakRef_1405C8590
{
    void* pObject;
    RefCount_1405C8590* pRep;

    WeakRef_1405C8590(const WeakRef_1405C8590& other) : pObject(other.pObject), pRep(other.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct Record_1405C8590
{
    SmallArray_1405C8590 tItems;            // 0x00
    WeakRef_1405C8590 tOwner;               // 0x58
};

// Copy-constructs a record in place.
// 0x00000001405C8590
void sub_00000001405C8590(void* pAllocator, Record_1405C8590* pDest, const Record_1405C8590* pSource)
{
    (void)pAllocator;
    new (pDest) Record_1405C8590(*pSource);
}
