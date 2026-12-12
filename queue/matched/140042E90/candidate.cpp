extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
struct _RTL_CONDITION_VARIABLE { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall InitializeConditionVariable(_RTL_CONDITION_VARIABLE* pCondition);

extern _RTL_SRWLOCK g_0000000141E50990;   // 0x0000000141E50990
extern _RTL_CONDITION_VARIABLE g_0000000141E50998;   // 0x0000000141E50998
extern _RTL_CONDITION_VARIABLE g_0000000141E509A0;   // 0x0000000141E509A0
extern int g_0000000141E509A8;   // 0x0000000141E509A8
void sub_00000001415BCC30();   // 0x00000001415BCC30

// Sets up a lock, two condition variables and a counter, and registers their teardown.
// 0x0000000140042E90
int sub_0000000140042E90()
{
    InitializeSRWLock(&g_0000000141E50990);
    InitializeConditionVariable(&g_0000000141E50998);
    InitializeConditionVariable(&g_0000000141E509A0);
    g_0000000141E509A8 = 0;
    return atexit(sub_00000001415BCC30);
}
