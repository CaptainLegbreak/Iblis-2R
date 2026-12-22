#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_1401448F0
{
    unsigned char aUnknown00[0x48];
    int nState;                              // +0x48
    unsigned char aUnknownEnd[0x50 - 0x48 - 4];
};

struct Vector_0000000140144AE0
{
    void sub_00000001401449B0(unsigned long long nNewSize);   // 0x00000001401449B0
    Slot_1401448F0* pData;                         // +0x00
    unsigned long long nCount;               // +0x08
};


struct Owner_1401448F0
{
    void* pUnknown;
    Vector_0000000140144AE0 tSlots;
    unsigned char aUnk18[0x168 - 0x18];
    unsigned long long nNext;
    _RTL_SRWLOCK tLock;
    bool bActive;

    void EnsureSlots()
    {
        if (!tSlots.nCount)
            (&tSlots)->sub_00000001401449B0(4);
    }
};

// Lazily initialize and activate the next slot under the exclusive lock.
// 0x00000001401448F0
Slot_1401448F0* sub_00000001401448F0(Owner_1401448F0* pOwner)
{
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->EnsureSlots();
    Slot_1401448F0* pSlot;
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
