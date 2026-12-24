struct SRWLOCK_1409D43A0 { void* Ptr; };
struct CONDITION_VARIABLE_1409D43A0 { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK_1409D43A0* pLock);
extern "C" __declspec(dllimport) int __stdcall SleepConditionVariableSRW(CONDITION_VARIABLE_1409D43A0* pCondition, SRWLOCK_1409D43A0* pLock, unsigned long nMilliseconds, unsigned long nFlags);

struct Worker_00000001409D43A0
{
    unsigned char pad0[0x510];
    int nDone;                         // 0x510
    int nTotal;                        // 0x514
    unsigned char pad518[0x30];
    SRWLOCK_1409D43A0 lock;                     // 0x548
    CONDITION_VARIABLE_1409D43A0 condition;     // 0x550

    void WaitAll();
};

struct Guard_1409D43A0
{
    SRWLOCK_1409D43A0& tLock;
    Guard_1409D43A0(SRWLOCK_1409D43A0& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_1409D43A0() { ReleaseSRWLockExclusive(&tLock); }
};

// 0x00000001409D43A0
void Worker_00000001409D43A0::WaitAll()
{
    if (nDone == nTotal)
        return;
    Guard_1409D43A0 tGuard(lock);
    while (nDone != nTotal)
        SleepConditionVariableSRW(&condition, &lock, 0xFFFFFFFF, 0);
}
