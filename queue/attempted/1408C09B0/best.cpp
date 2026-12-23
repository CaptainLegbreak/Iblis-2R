extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedOr(long volatile* pValue, long nMask);
#pragma intrinsic(_InterlockedOr)

struct Target_1408C09B0
{
    char unk0x0000[0x3320];
    long volatile nFlags;                   // 0x3320
    volatile int nWaiting;                           // 0x3324
};

// One entry of the hash-to-target table: which bit to raise on which target.
struct Entry_1408C09B0
{
    int nBit;                               // 0x00
    unsigned int nHash;                     // 0x04
    Target_1408C09B0* pTarget;              // 0x08
};

struct Table_1408C09B0
{
    char unk0x0000[0x3108];
    Entry_1408C09B0* pEntries;              // 0x3108
    unsigned long long nEntries;            // 0x3110
};

struct Request_1408C09B0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
    char unk0x10[0x20 - 0x10];
    Table_1408C09B0* pTable;                // 0x20
};

struct Slot_1408C09B0
{
    char aData[0x180];
};

struct State_1408C09B0
{
    char unk0x0000[0x6750];
    Slot_1408C09B0 aSlots[3];               // 0x6750
    char unk0x6BD0[0x6BD4 - 0x6BD0];
    unsigned int nCurrent;                  // 0x6BD4
};

struct Ring_1408C09B0 { Slot_1408C09B0* p; Slot_1408C09B0* At(unsigned int n) const { return &p[n]; } };
inline Slot_1408C09B0* std_get(Slot_1408C09B0 (&a)[3], unsigned int n) { Slot_1408C09B0* p = a; const long long i = n; return p + i; }
struct Derived_1408C09B0 : State_1408C09B0 { Slot_1408C09B0* Current() { Slot_1408C09B0* p = this ? aSlots : nullptr; return p + nCurrent; } };
inline int Load(const int* p) { int n = *p; _ReadWriteBarrier(); return n; }
struct Owner_1408C09B0
{
    char unk0x00[0x8];
    State_1408C09B0* pState;                // 0x08
};

void sub_00000001408D1F30(Slot_1408C09B0* pSlot, Request_1408C09B0* pRequest, Request_1408C09B0* pSource, void* pFirst);   // 0x00000001408D1F30
void sub_00000001408D2340(Slot_1408C09B0* pSlot, Request_1408C09B0* pRequest, Request_1408C09B0* pSource, void* pSecond);   // 0x00000001408D2340
void sub_00000001408FBC50(Target_1408C09B0* pTarget);   // 0x00000001408FBC50

// Hands the request to the current slot by whichever part it carries, then raises the request's bit on the target
// registered for hash 0x7828B784 and wakes it when it waits.
// 0x00000001408C09B0
void sub_00000001408C09B0(Owner_1408C09B0* pThis, Request_1408C09B0* pRequest)
{
    Slot_1408C09B0* pSlot = &pThis->pState->aSlots[pThis->pState->nCurrent];
    if (pRequest->pFirst)
        sub_00000001408D1F30(pSlot, pRequest, pRequest, pRequest->pFirst);
    else if (pRequest->pSecond)
        sub_00000001408D2340(pSlot, pRequest, pRequest, pRequest->pSecond);
    Table_1408C09B0* pTable = pRequest->pTable;
    Entry_1408C09B0* pEntry = pTable->pEntries;
    Entry_1408C09B0* pEnd = pTable->pEntries + pTable->nEntries;
    while (pEntry != pEnd && pEntry->nHash != 0x7828B784)
        ++pEntry;
    _InterlockedOr(&pEntry->pTarget->nFlags, 1 << pEntry->nBit);
    if (pEntry->pTarget->nWaiting)
        sub_00000001408FBC50(pEntry->pTarget);
}
