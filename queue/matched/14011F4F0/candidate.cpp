#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_14011F4F0
{
    unsigned char aUnknown00[0x48];
    int nState;                              // +0x48
    unsigned char aUnknownEnd[0x50 - 0x48 - 4];
};

struct Vector_000000014011F6E0
{
    void sub_000000014011F5B0(unsigned long long nNewSize);   // 0x000000014011F5B0
    Slot_14011F4F0* pData;                         // +0x00
    unsigned long long nCount;               // +0x08
};


struct Owner_14011F4F0
{
    void* pUnknown;
    Vector_000000014011F6E0 tSlots;
    unsigned char aUnk18[0x168 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            (&tSlots)->sub_000000014011F5B0(4);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x000000014011F4F0
Slot_14011F4F0* sub_000000014011F4F0(Owner_14011F4F0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_14011F4F0* pSlot;
    if (pOwner->bActive)
        pSlot = &pOwner->tSlots.pData[pOwner->nNext];
    else
    {
        pOwner->EnsureSlots();
        pSlot = &pOwner->tSlots.pData[pOwner->nNext];
        _ReadWriteBarrier(); // Finish selecting the slot before publishing the active flag.
        pOwner->bActive = true;
        pSlot->nState = 1;
    }
    ReleaseSRWLockExclusive(&pOwner->tLock);
    return pSlot;
}
