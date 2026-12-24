extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

extern _RTL_SRWLOCK g_0000000141D616E0;   // 0x0000000141D616E0
extern _RTL_CONDITION_VARIABLE g_0000000141D616E8;   // 0x0000000141D616E8
extern _RTL_CONDITION_VARIABLE g_0000000141D616F0;   // 0x0000000141D616F0
extern int g_0000000141D616F8;   // 0x0000000141D616F8
void sub_000000014152E490();   // 0x000000014152E490

// Sets up a lock, two condition variables and a counter, and registers their teardown.
// 0x0000000140042DE0
int sub_0000000140042DE0()
{
    InitializeSRWLock(&g_0000000141D616E0);
    InitializeConditionVariable(&g_0000000141D616E8);
    InitializeConditionVariable(&g_0000000141D616F0);
    g_0000000141D616F8 = 0;
    return atexit(sub_000000014152E490);
}
