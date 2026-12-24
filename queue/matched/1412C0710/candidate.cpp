struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Object_00000001412C0710 { char pad0[0x371]; bool bFlag; char pad372[0x378 - 0x372]; _RTL_SRWLOCK tLock; };

// 0x00000001412C0710
bool sub_00000001412C0710(Object_00000001412C0710* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    bool bFlag = pObject->bFlag;
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bFlag;
}
