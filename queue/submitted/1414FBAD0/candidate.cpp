struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guarded_1414FBAD0
{
    char pad_0000[0x28];    // 0x00
    void* pPending;         // 0x28
    char pad_0030[0xa8];    // 0x30
    void* aLock[1];         // 0xd8
};

// 0x00000001414FBAD0
bool sub_00000001414FBAD0(Guarded_1414FBAD0* pGuarded)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)pGuarded->aLock);
    bool bEmpty = pGuarded->pPending == nullptr;
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)pGuarded->aLock);
    return bEmpty;
}
