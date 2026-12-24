struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_1414808A0 { char pad0[0xD8]; _RTL_SRWLOCK tLock; };
void sub_00000001414808A0(Object_1414808A0* pObject);   // 0x00000001414808A0

// 0x000000014146D4E0
void sub_000000014146D4E0(Object_1414808A0* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    sub_00000001414808A0(pObject);
    ReleaseSRWLockExclusive(&pObject->tLock);
}
