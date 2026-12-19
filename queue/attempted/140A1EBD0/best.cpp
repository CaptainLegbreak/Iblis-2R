extern "C" __int64 _InterlockedAnd64(__int64 volatile* pValue, __int64 nMask);
#pragma intrinsic(_InterlockedAnd64)

struct _RTL_CRITICAL_SECTION_140A1EBD0 { char aOpaque[0x28]; };
typedef _RTL_CRITICAL_SECTION_140A1EBD0 CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct SlotOwner_140A1EBD0
{
    char unk00[0x28];
    __int64 volatile aUsed[1];              // 0x28, one bit per slot
};

struct SlotPool_140A1EBD0
{
    CRITICAL_SECTION tLock;                 // 0x00
    unsigned long long aUsed[1];            // 0x28, one bit per slot
};

struct ScopedLock_140A1EBD0
{
    CRITICAL_SECTION* pSection;
    explicit ScopedLock_140A1EBD0(CRITICAL_SECTION* pLock) : pSection(pLock)
    {
        if (pSection)
            EnterCriticalSection(pSection);
    }
    ~ScopedLock_140A1EBD0()
    {
        if (pSection)
            LeaveCriticalSection(pSection);
    }
};

struct Slot_140A1EBD0
{
    unsigned int nIndex;                    // 0x00
    char unk04[0x08 - 0x04];
    SlotOwner_140A1EBD0** ppOwners;         // 0x08
    char unk10[0x14 - 0x10];
    int nOwners;                            // 0x14
    bool bAllocated;                        // 0x18
    unsigned char nState;                   // 0x19
    char unk1A[0x20 - 0x1A];
    SlotPool_140A1EBD0* pPool;              // 0x20
};

// Gives a slot back: clears its bit in every owner's mask, then, under the pool's lock, in the pool's own mask, and
// marks the slot unallocated. E_INVALIDARG when it is not allocated, E_OUTOFMEMORY in state 1.
// 0x0000000140A1EBD0
long sub_0000000140A1EBD0(Slot_140A1EBD0* pSlot)
{
    if (!pSlot->bAllocated)
        return 0x80070057;
    if (pSlot->nState == 1)
        return 0x8007000E;
    for (int i = 0; i < pSlot->nOwners; ++i)
        _InterlockedAnd64(&pSlot->ppOwners[i]->aUsed[pSlot->nIndex >> 6], ~(1ull << (pSlot->nIndex & 0x3F)));
    unsigned int nIndex = pSlot->nIndex;
    unsigned int nWord = nIndex >> 6;
    unsigned char nShift = nIndex & 0x3F;
    unsigned long long nBit = 1ull << nShift;
    {
        ScopedLock_140A1EBD0 tLock(&pSlot->pPool->tLock);
        pSlot->pPool->aUsed[nWord] &= ~nBit;
        pSlot->nIndex = 0xFFFFFFFF;
        pSlot->bAllocated = false;
    }
    pSlot->bAllocated = false;
    return 0;
}
