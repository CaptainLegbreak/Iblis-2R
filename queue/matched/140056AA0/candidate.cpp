// A dynamic initializer: a global critical section with a spin count of 32, its destructor registered with atexit.
// The destructor passes the same global to DeleteCriticalSection (slot 0x1415DCA58), so this two-argument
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
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D83E0();   // 0x00000001415D83E0
extern CRITICAL_SECTION g_0000000141EBB1E8;   // 0x0000000141EBB1E8

// 0x0000000140056AA0
void sub_0000000140056AA0()
{
    InitializeCriticalSectionAndSpinCount(&g_0000000141EBB1E8, 0x20);
    atexit(sub_00000001415D83E0);
}
