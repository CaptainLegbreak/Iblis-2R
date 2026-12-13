struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Store_1414FBBA0
{
    char pad0[0xD8];
    _RTL_SRWLOCK tLock;     // 0xD8
};

void sub_000000014150EB80(Store_1414FBBA0* pStore, float fValue);   // 0x000000014150EB80

// 0x00000001414FBBA0
void sub_00000001414FBBA0(Store_1414FBBA0* pStore, float fValue)
{
    AcquireSRWLockExclusive(&pStore->tLock);
    sub_000000014150EB80(pStore, fValue);
    ReleaseSRWLockExclusive(&pStore->tLock);
}
