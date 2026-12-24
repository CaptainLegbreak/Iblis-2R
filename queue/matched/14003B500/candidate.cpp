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
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152AEC0();   // 0x000000014152AEC0
extern CRITICAL_SECTION g_0000000141D3A148;   // 0x0000000141D3A148

// 0x000000014003B500
void sub_000000014003B500()
{
    InitializeCriticalSection(&g_0000000141D3A148);
    atexit(sub_000000014152AEC0);
}
