struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct Value_1414ED3B0
{
    unsigned long long aData[2];
};

struct Guarded_1414ED3B0
{
    _RTL_SRWLOCK tLock;             // 0x00
    Value_1414ED3B0 tValue;         // 0x08

    Value_1414ED3B0 Get()
    {
        AcquireSRWLockExclusive(&tLock);
        Value_1414ED3B0 tResult = tValue;
        ReleaseSRWLockExclusive(&tLock);
        return tResult;
    }
};

struct Owner_1414ED3B0
{
    char pad[0x100];
    Guarded_1414ED3B0 tFirst;       // 0x100
    Guarded_1414ED3B0 tSecond;      // 0x118
};

// Copies out the value of the first (kind 0) or second (kind 1) lock-guarded slot; any other kind fails.
// 0x00000001414ED3B0
bool sub_00000001414ED3B0(Owner_1414ED3B0* pThis, int nKind, Value_1414ED3B0* pOut)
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
    if (sub_00000001414DDBA0())
    {
        sub_00000001414DDBA0();
    }
    return false;
}
