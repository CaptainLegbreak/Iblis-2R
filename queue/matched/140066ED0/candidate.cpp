struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D39D58;   // 0x0000000141D39D58
extern int g_0000000141E076A0;            // 0x0000000141E076A0
// state: 0 idle, 1 on, 2 off

// Switches the shared state on (from 0 or 2) or off (from 1) under its lock.
// 0x0000000140066ED0
void sub_0000000140066ED0(void* pThis, const bool* pEnable)
{
    if (*pEnable)
    {
        AcquireSRWLockExclusive(&g_0000000141D39D58);
        if ((g_0000000141E076A0 & ~2) == 0)
            g_0000000141E076A0 = 1;
        ReleaseSRWLockExclusive(&g_0000000141D39D58);
    }
    else
    {
        AcquireSRWLockExclusive(&g_0000000141D39D58);
        if (g_0000000141E076A0 == 1)
            g_0000000141E076A0 = 2;
        ReleaseSRWLockExclusive(&g_0000000141D39D58);
    }
}
