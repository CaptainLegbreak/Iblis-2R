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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCounted_140557FA0
{
    char unk0x00[0xC4];
    volatile long nRefCount;                // 0xC4
};

struct RefPtr_140557FA0
{
    RefCounted_140557FA0* pObject;

    RefPtr_140557FA0(const RefPtr_140557FA0& other)
        : pObject(other.pObject)
    {
        if (pObject)
            _InterlockedExchangeAdd(&pObject->nRefCount, 1);
    }
};

struct Payload_14025E210
{
    long long data[0x17];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Entry_140557FA0
{
    int nA;                     // 0x00
    unsigned char nB;           // 0x04
    int nC;                     // 0x08
    Payload_14025E210 tPayload; // 0x10
    RefPtr_140557FA0 rRef;      // 0xC8
};

struct Object_140557FA0
{
    Entry_140557FA0* pData;                     // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    Entry_140557FA0 aInline[8];                 // 0x18
    RefPtr_140557FA0 rShared;                   // 0x698
};

static __forceinline void CopyEntries_140557FA0(const Entry_140557FA0* pBegin, const Entry_140557FA0* pEnd, Entry_140557FA0* pOut)
{
    for (; pBegin != pEnd; ++pBegin, ++pOut)
        new (pOut) Entry_140557FA0(*pBegin);
}

static __forceinline void AssignRange_140557FA0(Object_140557FA0* pDest, const Entry_140557FA0* pBegin, const Entry_140557FA0* pEnd)
{
    long long nCount = pEnd - pBegin;
    if (nCount != 0)
    {
        if ((unsigned long long)nCount > 8)
        {
            pDest->pData = (Entry_140557FA0*)sub_0000000140B3AC60()->Allocate(nCount * sizeof(Entry_140557FA0), 16);
            pDest->nCapacity = nCount;
            pDest->bNotOwned = 0;
        }
        CopyEntries_140557FA0(pBegin, pEnd, pDest->pData);
        pDest->nCount = nCount;
    }
}

// 0x0000000140557FA0
void sub_0000000140557FA0(void* pUnused, Object_140557FA0* pDest, const Object_140557FA0* pSource)
{
    pDest->nCapacity = 8;
    pDest->bNotOwned = 1;
    pDest->pData = pDest->aInline;
    pDest->nCount = 0;
    AssignRange_140557FA0(pDest, pSource->pData, pSource->pData + pSource->nCount);
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    new (&pDest->rShared) RefPtr_140557FA0(pSource->rShared);
}
