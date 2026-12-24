typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern CRITICAL_SECTION g_0000000141C77170[];   // 0x0000000141C77170

// 0x00000001414FEDCC
void sub_00000001414FEDCC(int nLock)
{
    LeaveCriticalSection(&g_0000000141C77170[nLock]);
}
