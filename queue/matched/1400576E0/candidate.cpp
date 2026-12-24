// A dynamic initializer: a global critical section with a spin count of 32, its destructor registered with atexit.
// The destructor passes the same global to DeleteCriticalSection (slot 0x14154EA40), so this two-argument
// initializer whose result is ignored is InitializeCriticalSectionAndSpinCount.
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549F20();   // 0x0000000141549F20
extern CRITICAL_SECTION g_0000000141DCC980;   // 0x0000000141DCC980

// 0x00000001400576E0
void sub_00000001400576E0()
{
    InitializeCriticalSectionAndSpinCount(&g_0000000141DCC980, 0x20);
    atexit(sub_0000000141549F20);
}
