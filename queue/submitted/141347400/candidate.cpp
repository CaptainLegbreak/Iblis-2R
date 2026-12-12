struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Object_0000000141347400 { char pad0[0x371]; bool bFlag; char pad372[0x378 - 0x372]; _RTL_SRWLOCK tLock; };

// 0x0000000141347400
bool sub_0000000141347400(Object_0000000141347400* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    bool bFlag = pObject->bFlag;
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bFlag;
}
