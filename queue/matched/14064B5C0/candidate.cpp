struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Registry_14064ACE0;

void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0

struct Owner_14064B5C0
{
    char pad_0000[0x20];   // 0x00
    Registry_14064ACE0* pQueue;   // 0x20
    void* aLock[1];        // 0x28
};

// 0x000000014064B5C0
void sub_000000014064B5C0(Owner_14064B5C0* pOwner, void* pItem)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
    sub_0000000140BBDAF0(pOwner->pQueue, pItem);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
}
