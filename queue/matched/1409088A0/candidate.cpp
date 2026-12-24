// iblis: std:c++17
#include <new>
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A reference-counted object: its count comes first.
struct RefCounted_1409088A0
{
    volatile long nRefs;           // 0x00
};

// A counted reference: copying it adds one.
struct Ref_1409088A0
{
    RefCounted_1409088A0* pObject;

    Ref_1409088A0(const Ref_1409088A0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefs, 1);
    }
};

// An array of references: 63-bit capacity, top bit set while the storage is not the array's own.
struct RefArray_1409088A0
{
    Ref_1409088A0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: the storage is not the array's own

    RefArray_1409088A0(const RefArray_1409088A0& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        Assign(tOther.pData, tOther.pData + tOther.nSize);
    }

    void Assign(const Ref_1409088A0* pFrom, const Ref_1409088A0* pEnd)
    {
        unsigned long long nCount = pEnd - pFrom;
        Ref_1409088A0* pTo = (Ref_1409088A0*)sub_0000000140B3AC60()->Allocate(nCount * 8, 16);
        pData = pTo;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
        for (; pFrom != pEnd; ++pFrom, ++pTo)
            new (pTo) Ref_1409088A0(*pFrom);
        nSize = nCount;
    }
};

// A keyed list of references (0x20 bytes).
struct Entry_1409088A0
{
    int nKey;                       // 0x00
    RefArray_1409088A0 tRefs;       // 0x08
};

// Copy-constructs [pFirst, pLast) into the raw storage at pDest; returns the end of what it made.
// 0x00000001409088A0
Entry_1409088A0* sub_00000001409088A0(const Entry_1409088A0* pFirst, const Entry_1409088A0* pLast, Entry_1409088A0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) Entry_1409088A0(*pFirst);
    return pDest;
}
