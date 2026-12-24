// Visits every slot of a ring once, oldest first (starting just after the newest), each under the ring's lock.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_1409A33C0
{
    char data[0x10];
};

struct Owner_1409A33C0
{
    void* pUnk0x00;                         // 0x00
    Node_1409A33C0 aSlots[3];               // 0x08
    unsigned int nNewest;                   // 0x38
    unsigned int nCount;                    // 0x3C
    _RTL_SRWLOCK tLock;                     // 0x40
};

void sub_00000001409A33C0(Owner_1409A33C0* pThis, Node_1409A33C0* pHead);   // 0x00000001409A33C0

// 0x00000001409A3270
void sub_00000001409A3270(Owner_1409A33C0* pRing)
{
    for (unsigned int i = 0; i < pRing->nCount; ++i)
    {
        AcquireSRWLockExclusive(&pRing->tLock);
        sub_00000001409A33C0(pRing, &pRing->aSlots[(pRing->nNewest + 1 + i) % pRing->nCount]);
        ReleaseSRWLockExclusive(&pRing->tLock);
    }
}
