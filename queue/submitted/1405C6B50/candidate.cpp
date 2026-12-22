// iblis: std:c++17
// Copies an object made of a small vector of 0xD0-byte entries (eight stored inline) and
// one shared reference: allocates when more than eight entries are needed, copies each
// entry (taking new references) and then the trailing reference.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00
{
    virtual void v0() = 0;
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign) = 0;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCounted_1405C6B50
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_1405C6B50
{
    RefCounted_1405C6B50* pObject;

    RefPtr_1405C6B50(const RefPtr_1405C6B50& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct Payload_1402A5F60
{
    long long data[0x17];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Entry_1405C6B50
{
    int nA;                     // 0x00
    unsigned char nB;           // 0x04
    int nC;                     // 0x08
    Payload_1402A5F60 tPayload; // 0x10
    RefPtr_1405C6B50 rRef;      // 0xC8
};

struct Object_1405C6B50
{
    Entry_1405C6B50* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Entry_1405C6B50 aInline[8];                 // 0x18
    RefPtr_1405C6B50 rShared;                   // 0x698
};

static __forceinline void CopyEntries_1405C6B50(const Entry_1405C6B50* pBegin, const Entry_1405C6B50* pEnd, Entry_1405C6B50* pOut)
{
    for (; pBegin != pEnd; ++pBegin, ++pOut)
        new (pOut) Entry_1405C6B50(*pBegin);
}

static __forceinline void AssignRange_1405C6B50(Object_1405C6B50* pDest, const Entry_1405C6B50* pBegin, const Entry_1405C6B50* pEnd)
{
    long long nCount = pEnd - pBegin;
    if (nCount != 0)
    {
        if ((unsigned long long)nCount > 8)
        {
            pDest->pData = (Entry_1405C6B50*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_1405C6B50), 16);
            pDest->nCapacity = nCount;
            pDest->bNotOwned = 0;
        }
        CopyEntries_1405C6B50(pBegin, pEnd, pDest->pData);
        pDest->nCount = nCount;
    }
}

// 0x00000001405C6B50
void sub_00000001405C6B50(void* pUnused, Object_1405C6B50* pDest, const Object_1405C6B50* pSource)
{
    pDest->nCapacity = 8;
    pDest->bNotOwned = 1;
    pDest->pData = pDest->aInline;
    pDest->nCount = 0;
    AssignRange_1405C6B50(pDest, pSource->pData, pSource->pData + pSource->nCount);
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    new (&pDest->rShared) RefPtr_1405C6B50(pSource->rShared);
}
