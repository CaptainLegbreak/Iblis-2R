#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs slot 1 is the allocator's aligned allocate

struct Owner_98D5A0
{
    void* payload;
    unsigned long long key;
    long refs;
};
void sub_000000014098D5A0(Owner_98D5A0* pOwner);   // 0x000000014098D5A0

// A counted reference to a registry owner: copying adds a reference, moving leaves the source empty.
struct OwnerRef_1409B32F0
{
    Owner_98D5A0* pOwner;

    OwnerRef_1409B32F0(const OwnerRef_1409B32F0& other) : pOwner(other.pOwner)
    {
        if (pOwner)
            _InterlockedExchangeAdd(&pOwner->refs, 1);
    }
    OwnerRef_1409B32F0(OwnerRef_1409B32F0&& other) : pOwner(other.pOwner)
    {
        other.pOwner = nullptr;
    }
    ~OwnerRef_1409B32F0()
    {
        if (pOwner)
            sub_000000014098D5A0(pOwner);
    }
};

struct RefArray_1409B32F0
{
    OwnerRef_1409B32F0* pData;                     // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};

inline void* Allocate_1409B32F0(RefArray_1409B32F0* pArray, unsigned long long nMinimum)
{
    unsigned long long nCapacity = (pArray->nCapacity >> 1) + pArray->nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    pArray->nCapacity = nCapacity;
    return sub_0000000140BB4BD0()->Allocate(nCapacity * sizeof(OwnerRef_1409B32F0), 16);
}

inline void Reserve_1409B32F0(RefArray_1409B32F0* pArray, unsigned long long nMinimum)
{
    if (nMinimum > pArray->nCapacity)
    {
        OwnerRef_1409B32F0* pNew = (OwnerRef_1409B32F0*)Allocate_1409B32F0(pArray, nMinimum);
        OwnerRef_1409B32F0* pOut = pNew;
        OwnerRef_1409B32F0* pEnd = pArray->pData + pArray->nCount;
        for (OwnerRef_1409B32F0* pIn = pArray->pData; pIn != pEnd; ++pIn, ++pOut)
            new (pOut) OwnerRef_1409B32F0(static_cast<OwnerRef_1409B32F0&&>(*pIn));
        pEnd = pArray->pData + pArray->nCount;
        for (OwnerRef_1409B32F0* pIn = pArray->pData; pIn != pEnd; ++pIn)
            pIn->~OwnerRef_1409B32F0();
        if (!pArray->bFlag)
        {
            void* pOld = pArray->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pArray->pData = pNew;
        pArray->bFlag = 0;
    }
}

// Appends a counted reference, growing the storage by half when full; the value may live in the array itself.
// 0x00000001409B32F0
void sub_00000001409B32F0(RefArray_1409B32F0* pArray, const OwnerRef_1409B32F0* pValue)
{
    unsigned long long nIndex = pValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        Reserve_1409B32F0(pArray, pArray->nCapacity + 1);
    OwnerRef_1409B32F0* pDest = &pArray->pData[pArray->nCount];
    if (nIndex < pArray->nCount)
        new (pDest) OwnerRef_1409B32F0(pArray->pData[nIndex]);
    else
        new (pDest) OwnerRef_1409B32F0(*pValue);
    ++pArray->nCount;
}
