struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_00000001409C3B70_Result
{
    sub_00000001409C3B70_Result(const sub_00000001409C3B70_Result& tOther);
    ~sub_00000001409C3B70_Result();
    void* aUnk[2];
};

struct sub_00000001409C3B70_LockGuard
{
    _RTL_SRWLOCK* pLock;
    sub_00000001409C3B70_LockGuard(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~sub_00000001409C3B70_LockGuard() { ReleaseSRWLockExclusive(pLock); }
};

struct sub_00000001409C3B70_Guarded
{
    char aUnk00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28

    sub_00000001409C3B70_Result FlushInternal();  // 0x00000001409C6650
    sub_00000001409C3B70_Result Get();
};

// 0x00000001409C3B70
sub_00000001409C3B70_Result sub_00000001409C3B70_Guarded::Get()
{
    sub_00000001409C3B70_LockGuard tGuard(&tLock);
    return FlushInternal();
}
