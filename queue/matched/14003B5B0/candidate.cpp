// A dynamic initializer: a global critical section, its destructor registered with atexit.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* lpCriticalSection);
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9630();   // 0x00000001415B9630
extern CRITICAL_SECTION g_0000000141E293C8;   // 0x0000000141E293C8

// 0x000000014003B5B0
void sub_000000014003B5B0()
{
    InitializeCriticalSection(&g_0000000141E293C8);
    atexit(sub_00000001415B9630);
}
