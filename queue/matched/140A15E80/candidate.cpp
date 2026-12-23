// Visits every slot of a ring once, oldest first (starting just after the newest), each under the ring's lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_140A15FD0
{
    char data[0x10];
};

struct Owner_140A15FD0
{
    void* pUnk0x00;                         // 0x00
    Node_140A15FD0 aSlots[3];               // 0x08
    unsigned int nNewest;                   // 0x38
    unsigned int nCount;                    // 0x3C
    _RTL_SRWLOCK tLock;                     // 0x40
};

void sub_0000000140A15FD0(Owner_140A15FD0* pThis, Node_140A15FD0* pHead);   // 0x0000000140A15FD0

// 0x0000000140A15E80
void sub_0000000140A15E80(Owner_140A15FD0* pRing)
{
    for (unsigned int i = 0; i < pRing->nCount; ++i)
    {
        AcquireSRWLockExclusive(&pRing->tLock);
        sub_0000000140A15FD0(pRing, &pRing->aSlots[(pRing->nNewest + 1 + i) % pRing->nCount]);
        ReleaseSRWLockExclusive(&pRing->tLock);
    }
}
