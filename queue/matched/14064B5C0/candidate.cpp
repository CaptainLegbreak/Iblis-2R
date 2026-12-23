struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Control_140BBD210;

void sub_0000000140BBDAF0(Control_140BBD210* pControl, void* p);   // 0x0000000140BBDAF0

struct Owner_14064B5C0
{
    char pad_0000[0x20];   // 0x00
    Control_140BBD210* pQueue;   // 0x20
    void* aLock[1];        // 0x28
};

// 0x000000014064B5C0
void sub_000000014064B5C0(Owner_14064B5C0* pOwner, void* pItem)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
    sub_0000000140BBDAF0(pOwner->pQueue, pItem);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pOwner->aLock);
}
