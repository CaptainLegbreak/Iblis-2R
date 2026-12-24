struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guarded_1409C30F0
{
    char unk0x00[0x28];
    _RTL_SRWLOCK lock;                          // 0x28
    char unk0x30[0xA0 - 0x30];
    void* pValue;                           // 0xA0
};

// 0x00000001409C30F0
void sub_00000001409C30F0(Guarded_1409C30F0* pGuarded, void* pValue)
{
    AcquireSRWLockExclusive(&pGuarded->lock);
    pGuarded->pValue = pValue;
    ReleaseSRWLockExclusive(&pGuarded->lock);
}
