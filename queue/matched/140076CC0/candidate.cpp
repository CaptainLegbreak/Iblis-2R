#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140076CC0
{
    unsigned char aUnknown00[0x58];
    int nState;                              // +0x58
    unsigned char aUnknownEnd[0x60 - 0x58 - 4];
};

struct Vector_0000000140078120
{
    void sub_0000000140077910(unsigned long long nNewSize);   // 0x0000000140077910
    Slot_140076CC0* pData;                         // +0x00
    long long nCapacity;               // +0x08
};


struct Owner_140076CC0
{
    void* pUnknown;
    Vector_0000000140078120 tSlots;
    unsigned char aUnk18[0x88 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCapacity)
            (&tSlots)->sub_0000000140077910(1);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x0000000140076CC0
Slot_140076CC0* sub_0000000140076CC0(Owner_140076CC0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_140076CC0* pSlot;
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
