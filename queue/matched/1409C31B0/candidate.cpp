struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001409C31B0_Result
{
    sub_00000001409C31B0_Result(const sub_00000001409C31B0_Result& tOther);
    ~sub_00000001409C31B0_Result();
    void* aUnk[2];
};

struct sub_00000001409C31B0_LockGuard
{
    _RTL_SRWLOCK* pLock;
    sub_00000001409C31B0_LockGuard(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~sub_00000001409C31B0_LockGuard() { ReleaseSRWLockExclusive(pLock); }
};

struct sub_00000001409C31B0_Guarded
{
    char aUnk00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28

    sub_00000001409C31B0_Result FlushInternal();  // 0x00000001409C3450
    sub_00000001409C31B0_Result Get();
};

// 0x00000001409C31B0
sub_00000001409C31B0_Result sub_00000001409C31B0_Guarded::Get()
{
    sub_00000001409C31B0_LockGuard tGuard(&tLock);
    return FlushInternal();
}
