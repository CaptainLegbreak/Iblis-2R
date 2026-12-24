struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Owner_141480760
{
    void sub_0000000141480760(unsigned long long nNowMs);   // 0x0000000141480760
    char pad0[0xD8];
    _RTL_SRWLOCK tLock;     // 0xD8
};


// 0x000000014146D520
void sub_000000014146D520(Owner_141480760* pStore, void* pItem)
{
    AcquireSRWLockExclusive(&pStore->tLock);
    pStore->sub_0000000141480760((unsigned long long)pItem);
    ReleaseSRWLockExclusive(&pStore->tLock);
}
