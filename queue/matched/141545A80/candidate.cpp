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

extern bool g_0000000141D65400;                         // 0x0000000141D65400
extern CRITICAL_SECTION g_0000000141D65430;              // 0x0000000141D65430

// 0x0000000141545A80
void sub_0000000141545A80()
{
    if (g_0000000141D65400)
        LeaveCriticalSection(&g_0000000141D65430);
}
