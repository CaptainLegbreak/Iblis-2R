// Visits every slot of a ring once, oldest first (starting just after the newest), each under the ring's lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Slot_140A15E80
{
    char data[0x10];
};

struct Ring_140A15E80
{
    void* pUnk0x00;                         // 0x00
    Slot_140A15E80 aSlots[3];               // 0x08
    unsigned int nNewest;                   // 0x38
    unsigned int nCount;                    // 0x3C
    _RTL_SRWLOCK tLock;                     // 0x40
};

void sub_0000000140A15FD0(Ring_140A15E80* pRing, Slot_140A15E80* pSlot);   // 0x0000000140A15FD0

// 0x0000000140A15E80
void sub_0000000140A15E80(Ring_140A15E80* pRing)
{
    for (unsigned int i = 0; i < pRing->nCount; ++i)
    {
        AcquireSRWLockExclusive(&pRing->tLock);
        sub_0000000140A15FD0(pRing, &pRing->aSlots[(pRing->nNewest + 1 + i) % pRing->nCount]);
        ReleaseSRWLockExclusive(&pRing->tLock);
    }
}
