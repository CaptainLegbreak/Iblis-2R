extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedOr(long volatile* pValue, long nMask);
#pragma intrinsic(_InterlockedOr)

struct Target_14084F4B0
{
    char unk0x0000[0x3320];
    long volatile nFlags;                   // 0x3320
    volatile int nWaiting;                           // 0x3324
};

// One entry of the hash-to-target table: which bit to raise on which target.
struct Entry_14084F4B0
{
    int nBit;                               // 0x00
    unsigned int nHash;                     // 0x04
    Target_14084F4B0* pTarget;              // 0x08
};

struct Table_14084F4B0
{
    char unk0x0000[0x3108];
    Entry_14084F4B0* pEntries;              // 0x3108
    unsigned long long nEntries;            // 0x3110
};

struct Request_14084F4B0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    char unk0x10[0x20 - 0x10];
    Table_14084F4B0* pTable;                // 0x20
};

struct Slot_14084F4B0
{
    char aData[0x180];
};

struct State_14084F4B0
{
    char unk0x0000[0x6750];
    Slot_14084F4B0 aSlots[3];               // 0x6750
    char unk0x6BD0[0x6BD4 - 0x6BD0];
    unsigned int nCurrent;                  // 0x6BD4
};

struct Ring_14084F4B0 { Slot_14084F4B0* p; Slot_14084F4B0* At(unsigned int n) const { return &p[n]; } };
inline Slot_14084F4B0* std_get(Slot_14084F4B0 (&a)[3], unsigned int n) { Slot_14084F4B0* p = a; const long long i = n; return p + i; }
struct Derived_14084F4B0 : State_14084F4B0 { Slot_14084F4B0* Current() { Slot_14084F4B0* p = this ? aSlots : nullptr; return p + nCurrent; } };
inline int Load(const int* p) { int n = *p; _ReadWriteBarrier(); return n; }
struct Owner_14084F4B0
{
    char unk0x00[0x8];
    State_14084F4B0* pState;                // 0x08
};

void sub_0000000140860A30(Slot_14084F4B0* pSlot, Request_14084F4B0* pRequest, Request_14084F4B0* pSource, void* pFirst);   // 0x0000000140860A30
void sub_0000000140860E40(Slot_14084F4B0* pSlot, Request_14084F4B0* pRequest, Request_14084F4B0* pSource, void* pSecond);   // 0x0000000140860E40
void sub_000000014088A860(Target_14084F4B0* pTarget);   // 0x000000014088A860

// Hands the request to the current slot by whichever part it carries, then raises the request's bit on the target
// registered for hash 0x7828B784 and wakes it when it waits.
// 0x000000014084F4B0
void sub_000000014084F4B0(Owner_14084F4B0* pThis, Request_14084F4B0* pRequest)
{
    Slot_14084F4B0* pSlot = &pThis->pState->aSlots[pThis->pState->nCurrent];
    if (pRequest->pFirst)
        sub_0000000140860A30(pSlot, pRequest, pRequest, pRequest->pFirst);
    else if (pRequest->pSecond)
        sub_0000000140860E40(pSlot, pRequest, pRequest, pRequest->pSecond);
    Table_14084F4B0* pTable = pRequest->pTable;
    Entry_14084F4B0* pEntry = pTable->pEntries;
    Entry_14084F4B0* pEnd = pTable->pEntries + pTable->nEntries;
    while (pEntry != pEnd && pEntry->nHash != 0x7828B784)
        ++pEntry;
    _InterlockedOr(&pEntry->pTarget->nFlags, 1 << pEntry->nBit);
    if (pEntry->pTarget->nWaiting)
        sub_000000014088A860(pEntry->pTarget);
}
