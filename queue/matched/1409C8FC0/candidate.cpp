// iblis: std:c++17
// Copy-constructs a record in place: two counted references to shared state, a locked copy of a shared pointer
// (empty when its object is already gone), three ints and a copy of the type-erased object in its storage.
#include <intrin.h>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_1409C8FC0
{
    char unk0x00[0xC4];
    long volatile nRefCount;                // 0xC4
};

struct Ref_1409C8FC0
{
    Shared_1409C8FC0* pShared;

    Ref_1409C8FC0(const Ref_1409C8FC0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }
};

struct RefCount_1409C8FC0
{
    virtual void Slot0();
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    __forceinline bool IncrefNz()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct Locked_1409C8FC0
{
    void* pObject;
    RefCount_1409C8FC0* pRep;

    Locked_1409C8FC0(const Locked_1409C8FC0& other) : pObject(other.pObject), pRep(other.pRep)
    {
        if (pRep && !pRep->IncrefNz())
            pObject = nullptr;
    }
};

struct Layout_1400781C0
{
    unsigned long long nSize;       // 0x00
    unsigned long long nAlign;      // 0x08
    bool bInline;                   // 0x10
};

class Target_1400781C0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void GetLayout(Layout_1400781C0* pLayout);   // +0x10
    virtual void Slot3();
    virtual void CopyTo(void* pMemory);                  // +0x20
};

// Storage of 0x28 bytes: holds the object itself, or a pointer to it on the heap with the low bit set.
struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(const Storage_1400781C0& other);
};

inline void CopyStorage_1409C8FC0(Storage_1400781C0* pDest, const Storage_1400781C0* pSource)
{
    Target_1400781C0* pTarget = (*(const unsigned char*)pSource & 1)
        ? (Target_1400781C0*)(pSource->aWords[0] & ~1ULL) : (Target_1400781C0*)pSource;
    if (!pTarget)
        return;
    Layout_1400781C0 tLayout;
    pTarget->GetLayout(&tLayout);
    unsigned long long nSize = tLayout.nSize;
    void* pMemory;
    if (tLayout.bInline && nSize <= 0x28 && tLayout.nAlign <= 8)
    {
        pMemory = pDest;
    }
    else
    {
        pMemory = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
        if (pMemory != pDest)
            pDest->aWords[0] = (unsigned long long)pMemory | 1;
    }
    pTarget->CopyTo(pMemory);
}

inline Storage_1400781C0::Storage_1400781C0(const Storage_1400781C0& other)
{
    aWords[0] = 1;
    CopyStorage_1409C8FC0(this, &other);
}

struct Record_1409C8FC0
{
    Ref_1409C8FC0 tFirst;                   // 0x00
    Locked_1409C8FC0 tLocked;               // 0x08
    Ref_1409C8FC0 tSecond;                  // 0x18
    int nA;                                 // 0x20
    int nB;                                 // 0x24
    int nC;                                 // 0x28
    Storage_1400781C0 tStorage;             // 0x30
};

// 0x00000001409C8FC0
void sub_00000001409C8FC0(Record_1409C8FC0* pDest, const Record_1409C8FC0& source)
{
    new (pDest) Record_1409C8FC0(source);
}
