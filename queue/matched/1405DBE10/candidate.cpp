struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140B431C0;

void sub_0000000140B437E0(Control_140B431C0* pControl, void* p);   // 0x0000000140B437E0

struct Owner_1405DBE10
{
    char pad_0000[0x20];   // 0x00
    Control_140B431C0* pQueue;   // 0x20
    void* aLock[1];        // 0x28
};

// 0x00000001405DBE10
void sub_00000001405DBE10(Owner_1405DBE10* pOwner, void* pItem)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
    sub_0000000140B437E0(pOwner->pQueue, pItem);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
}
