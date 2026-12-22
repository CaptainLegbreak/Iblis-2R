struct SRWLOCK_140A47090 { void* Ptr; };
struct CONDITION_VARIABLE_140A47090 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_140A47090* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_140A47090* pLock);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(CONDITION_VARIABLE_140A47090* pCondition, SRWLOCK_140A47090* pLock, unsigned long nMilliseconds, unsigned long nFlags);

struct Worker_0000000140A47090
{
    unsigned char pad0[0x510];
    int nDone;                         // 0x510
    int nTotal;                        // 0x514
    unsigned char pad518[0x30];
    SRWLOCK_140A47090 lock;                     // 0x548
    CONDITION_VARIABLE_140A47090 condition;     // 0x550

    void WaitAll();
};

struct Guard_140A47090
{
    SRWLOCK_140A47090& tLock;
    Guard_140A47090(SRWLOCK_140A47090& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140A47090() { ReleaseSRWLockExclusive(&tLock); }
};

// 0x0000000140A47090
void Worker_0000000140A47090::WaitAll()
{
    if (nDone == nTotal)
        return;
    Guard_140A47090 tGuard(lock);
    while (nDone != nTotal)
        SleepConditionVariableSRW(&condition, &lock, 0xFFFFFFFF, 0);
}
