// At exit: takes and drops the lock at 0x0000000141E50990, then resets the two condition variables.
struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E50990;   // 0x0000000141E50990
extern _RTL_CONDITION_VARIABLE g_0000000141E50998;// 0x0000000141E50998
extern _RTL_CONDITION_VARIABLE g_0000000141E509A0;// 0x0000000141E509A0

// 0x00000001415BCC30
void sub_00000001415BCC30()
{
    AcquireSRWLockExclusive(&g_0000000141E50990);
    ReleaseSRWLockExclusive(&g_0000000141E50990);
    g_0000000141E509A0.Ptr = 0;
    g_0000000141E50998.Ptr = 0;
}
