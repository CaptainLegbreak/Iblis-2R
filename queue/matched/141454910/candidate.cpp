struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guarded
{
    char aPadding[0x68];
    char aLock[0x18];
    void* pValue;
};

// 0x0000000141454910
void* sub_0000000141454910(Guarded* pGuarded)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pGuarded->aLock);
    void* pValue = pGuarded->pValue;
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pGuarded->aLock);
    return pValue;
}
