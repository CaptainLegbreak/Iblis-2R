struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_00000001414FBB10 { char pad0[0xD8]; _RTL_SRWLOCK tLock; };
void sub_000000014150EEE0(Object_00000001414FBB10* pObject);   // 0x000000014150EEE0

// 0x00000001414FBB10
void sub_00000001414FBB10(Object_00000001414FBB10* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    sub_000000014150EEE0(pObject);
    ReleaseSRWLockExclusive(&pObject->tLock);
}
