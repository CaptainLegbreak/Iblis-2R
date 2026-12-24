// At exit: takes and drops the lock at 0x0000000141D616E0, then resets the two condition variables.
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D616E0;   // 0x0000000141D616E0
extern _RTL_CONDITION_VARIABLE g_0000000141D616E8;// 0x0000000141D616E8
extern _RTL_CONDITION_VARIABLE g_0000000141D616F0;// 0x0000000141D616F0

// 0x000000014152E490
void sub_000000014152E490()
{
    AcquireSRWLockExclusive(&g_0000000141D616E0);
    ReleaseSRWLockExclusive(&g_0000000141D616E0);
    g_0000000141D616F0.Ptr = 0;
    g_0000000141D616E8.Ptr = 0;
}
