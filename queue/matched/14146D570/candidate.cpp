struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Store_14146D570
{
    char pad0[0xD8];
    _RTL_SRWLOCK tLock;     // 0xD8
};

void sub_0000000141480540(Store_14146D570* pStore, float fValue);   // 0x0000000141480540

// 0x000000014146D570
void sub_000000014146D570(Store_14146D570* pStore, float fValue)
{
    AcquireSRWLockExclusive(&pStore->tLock);
    sub_0000000141480540(pStore, fValue);
    ReleaseSRWLockExclusive(&pStore->tLock);
}
