// iblis: std:c++17
#include <new>

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Reserved();
    virtual void* Allocate(size_t nSize, size_t nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pair_1405599E0
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

// An array that keeps up to four entries in place; the top bit of the capacity marks the inline buffer.
struct SmallArray_1405599E0
{
    Pair_1405599E0* pData;                  // 0x00
    size_t nSize;                           // 0x08
    long long nCapacity;                       // 0x10
    Pair_1405599E0 aInline[4];              // 0x18

    SmallArray_1405599E0(const SmallArray_1405599E0& other)
        : pData(aInline), nSize(0), nCapacity((long long)0x8000000000000004ull)
    {
        const Pair_1405599E0* pBegin = other.pData;
        const Pair_1405599E0* pEnd = (other.pData) + other.nSize;
        auto nCount = pEnd - pBegin;
        if (nCount)
        {
            if ((unsigned long long)nCount > 4)
            {
                IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
                pData = (Pair_1405599E0*)pAllocator->Allocate(nCount * sizeof(Pair_1405599E0), 16);
                nCapacity = nCount & 0x7FFFFFFFFFFFFFFFull;
            }
            Pair_1405599E0* pTo = pData;
            for (const Pair_1405599E0* p = pBegin; p != pEnd; ++p, ++pTo)
                new (pTo) Pair_1405599E0(*p);
            nSize = nCount;
        }
    }
};

struct RefCount_1405599E0
{
    virtual void Destroy();
    long nUses;
    long nWeaks;
};

struct WeakRef_1405599E0
{
    void* pObject;
    RefCount_1405599E0* pRep;

    WeakRef_1405599E0(const WeakRef_1405599E0& other) : pObject(other.pObject), pRep(other.pRep)
    {
        if (pRep)
            _InterlockedExchangeAdd(&pRep->nWeaks, 1);
    }
};

struct Record_1405599E0
{
    SmallArray_1405599E0 tItems;            // 0x00
    WeakRef_1405599E0 tOwner;               // 0x58
};

// Copy-constructs a record in place.
// 0x00000001405599E0
void sub_00000001405599E0(void* pAllocator, Record_1405599E0* pDest, const Record_1405599E0* pSource)
{
    (void)pAllocator;
    new (pDest) Record_1405599E0(*pSource);
}
