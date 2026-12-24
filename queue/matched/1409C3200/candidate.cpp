struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001409C3200_Result
{
    sub_00000001409C3200_Result(const sub_00000001409C3200_Result& tOther);
    ~sub_00000001409C3200_Result();
    void* aUnk[2];
};

struct sub_00000001409C3200_LockGuard
{
    _RTL_SRWLOCK* pLock;
    sub_00000001409C3200_LockGuard(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~sub_00000001409C3200_LockGuard() { ReleaseSRWLockExclusive(pLock); }
};

struct sub_00000001409C3200_Guarded
{
    char aUnk00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28

    sub_00000001409C3200_Result GetUnlocked();  // 0x00000001409C35B0
    sub_00000001409C3200_Result Get();
};

// 0x00000001409C3200
sub_00000001409C3200_Result sub_00000001409C3200_Guarded::Get()
{
    sub_00000001409C3200_LockGuard tGuard(&tLock);
    return GetUnlocked();
}
