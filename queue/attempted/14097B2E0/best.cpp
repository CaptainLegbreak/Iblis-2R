// iblis: std:c++17
// Copy-constructs a range of 0x20-byte entries (an id and an array of reference-counted pointers) into raw
// storage: each array gets a new block from the process allocator and every pointer is copied with a reference
// added. Returns the end of the destination.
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

struct RefCounted_14097B2E0
{
    volatile long nRefs;   // 0x00
};

struct Ref_14097B2E0
{
    RefCounted_14097B2E0* p;

    Ref_14097B2E0(const Ref_14097B2E0& tOther) : p(tOther.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
};

struct RefArray_14097B2E0
{
    Ref_14097B2E0* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacityWord;       // 0x10 (bit 63 set: storage not owned)

    RefArray_14097B2E0(const RefArray_14097B2E0& tOther) : pData(nullptr), nSize(0), nCapacityWord(0)
    {
        const long long nBytes = tOther.nSize * sizeof(Ref_14097B2E0);
        const Ref_14097B2E0* pBegin = tOther.pData;
        const Ref_14097B2E0* pEnd = reinterpret_cast<const Ref_14097B2E0*>(reinterpret_cast<const char*>(pBegin) + nBytes);
        const unsigned long long nCount = nBytes / (long long)sizeof(Ref_14097B2E0);
        Ref_14097B2E0* const pFirstDest = (Ref_14097B2E0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Ref_14097B2E0), 0x10);
        pData = pFirstDest;
        nCapacityWord = nCount & 0x7FFFFFFFFFFFFFFF;
        const Ref_14097B2E0* const pFirst = pBegin;
        for (; pBegin != pEnd; ++pBegin)
        {
            // non-original form: the destination written as a byte offset from the first source element
            new (reinterpret_cast<Ref_14097B2E0*>(reinterpret_cast<char*>(pFirstDest) + (reinterpret_cast<const char*>(pBegin) - reinterpret_cast<const char*>(pFirst)))) Ref_14097B2E0(*pBegin);
        }
        nSize = nCount;
    }
};

struct Entry_14097B2E0
{
    int nId;                        // 0x00
    RefArray_14097B2E0 tRefs;       // 0x08
};

// 0x000000014097B2E0
Entry_14097B2E0* sub_000000014097B2E0(Entry_14097B2E0* pFirst, Entry_14097B2E0* pLast, Entry_14097B2E0* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
        new (pDest) Entry_14097B2E0(*pFirst);
    return pDest;
}
