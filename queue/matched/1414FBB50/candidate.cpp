struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Owner_14150EDA0
{
    void sub_000000014150EDA0(unsigned long long nNowMs);   // 0x000000014150EDA0
    char pad0[0xD8];
    _RTL_SRWLOCK tLock;     // 0xD8
};


// 0x00000001414FBB50
void sub_00000001414FBB50(Owner_14150EDA0* pStore, void* pItem)
{
    AcquireSRWLockExclusive(&pStore->tLock);
    pStore->sub_000000014150EDA0((unsigned long long)pItem);
    ReleaseSRWLockExclusive(&pStore->tLock);
}
