struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_000000014144F570();   // 0x000000014144F570

struct Value_14145ED80
{
    unsigned long long aData[2];
};

struct Guarded_14145ED80
{
    _RTL_SRWLOCK tLock;             // 0x00
    Value_14145ED80 tValue;         // 0x08

    Value_14145ED80 Get()
    {
        AcquireSRWLockExclusive(&tLock);
        Value_14145ED80 tResult = tValue;
        ReleaseSRWLockExclusive(&tLock);
        return tResult;
    }
};

struct Owner_14145ED80
{
    char pad[0x100];
    Guarded_14145ED80 tFirst;       // 0x100
    Guarded_14145ED80 tSecond;      // 0x118
};

// Copies out the value of the first (kind 0) or second (kind 1) lock-guarded slot; any other kind fails.
// 0x000000014145ED80
bool sub_000000014145ED80(Owner_14145ED80* pThis, int nKind, Value_14145ED80* pOut)
{
    switch (nKind)
    {
    case 0:
        *pOut = pThis->tFirst.Get();
        return true;
    case 1:
        *pOut = pThis->tSecond.Get();
        return true;
    }
    if (sub_000000014144F570())
    {
        sub_000000014144F570();
    }
    return false;
}
