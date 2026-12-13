struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Store_1414FBB50
{
    char pad0[0xD8];
    _RTL_SRWLOCK tLock;     // 0xD8
};

void sub_000000014150EDA0(Store_1414FBB50* pStore, void* pItem);   // 0x000000014150EDA0

// 0x00000001414FBB50
void sub_00000001414FBB50(Store_1414FBB50* pStore, void* pItem)
{
    AcquireSRWLockExclusive(&pStore->tLock);
    sub_000000014150EDA0(pStore, pItem);
    ReleaseSRWLockExclusive(&pStore->tLock);
}
