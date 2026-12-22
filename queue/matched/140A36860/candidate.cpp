struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140A36860_Result
{
    sub_0000000140A36860_Result(const sub_0000000140A36860_Result& tOther);
    ~sub_0000000140A36860_Result();
    void* aUnk[2];
};

struct sub_0000000140A36860_LockGuard
{
    _RTL_SRWLOCK* pLock;
    sub_0000000140A36860_LockGuard(_RTL_SRWLOCK* pNewLock) : pLock(pNewLock) { AcquireSRWLockExclusive(pLock); }
    ~sub_0000000140A36860_LockGuard() { ReleaseSRWLockExclusive(pLock); }
};

struct sub_0000000140A36860_Guarded
{
    char aUnk00[0x28];
    _RTL_SRWLOCK tLock;                     // 0x28

    sub_0000000140A36860_Result FlushInternal();  // 0x0000000140A39340
    sub_0000000140A36860_Result Get();
};

// 0x0000000140A36860
sub_0000000140A36860_Result sub_0000000140A36860_Guarded::Get()
{
    sub_0000000140A36860_LockGuard tGuard(&tLock);
    return FlushInternal();
}
