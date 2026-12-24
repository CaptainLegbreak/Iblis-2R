// At exit: deletes the static critical section at 0x0000000141FC8448.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

extern CRITICAL_SECTION g_0000000141FC8448;   // 0x0000000141FC8448

// 0x000000014152FFA0
void sub_000000014152FFA0()
{
    DeleteCriticalSection(&g_0000000141FC8448);
}
