// At exit: deletes the static critical section at 0x00000001420B7B08.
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

extern CRITICAL_SECTION g_00000001420B7B08;   // 0x00000001420B7B08

// 0x00000001415BE740
void sub_00000001415BE740()
{
    DeleteCriticalSection(&g_00000001420B7B08);
}
