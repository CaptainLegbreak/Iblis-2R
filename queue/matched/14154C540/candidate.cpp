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

extern CRITICAL_SECTION s_tLock;   // 0x0000000142532498

// 0x000000014154C540
void sub_000000014154C540()
{
    DeleteCriticalSection(&s_tLock);
}
