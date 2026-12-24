// Sets the shared value from a percentage under its lock, marking it changed when it differs or was already marked.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Shared_1405DE3D0
{
    _RTL_SRWLOCK tLock;   // 0x00
    char unk0x08[0x24];
    float fValue;   // 0x2C
    char unk0x30[0x35];
    bool bChanged;   // 0x65
};

// 0x00000001405DE3D0
void sub_00000001405DE3D0(Shared_1405DE3D0** ppShared, int nPercent)
{
    Shared_1405DE3D0* pShared = *ppShared;
    if (!pShared)
        return;
    float fValue = (float)nPercent / 100.0f;
    AcquireSRWLockExclusive(&pShared->tLock);
    bool bChanged = pShared->bChanged || pShared->fValue != fValue;
    pShared->fValue = fValue;
    pShared->bChanged = bChanged;
    ReleaseSRWLockExclusive(&pShared->tLock);
}
