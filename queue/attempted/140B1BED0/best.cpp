struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);

struct Shared_140B1BED0
{
    char pad00[0x10];
    _RTL_SRWLOCK tLock;   // 0x10
    char pad18[0x8];
    long nRefCount;       // 0x20
};

void sub_0000000140B1DBD0(Shared_140B1BED0* pShared);   // 0x0000000140B1DBD0

struct Guard_140B1BED0
{
    Shared_140B1BED0* pShared;   // 0x00
};

// Unlocks the shared object and drops the guard's reference, destroying it with the last one.
// 0x0000000140B1BED0
void sub_0000000140B1BED0(Guard_140B1BED0* pGuard)
{
    if (!pGuard->pShared)
        return;
    ReleaseSRWLockExclusive(&pGuard->pShared->tLock);
    Shared_140B1BED0* pShared = pGuard->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefCount, -1) == 0)
        sub_0000000140B1DBD0(pShared);
}
