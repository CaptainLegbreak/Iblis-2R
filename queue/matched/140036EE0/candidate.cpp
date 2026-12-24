extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D276E8; // 0x0000000141D276E8
void sub_0000000141526BE0(); // 0x0000000141526BE0

// 0x0000000140036EE0
int sub_0000000140036EE0()
{
    InitializeSRWLock(&g_0000000141D276E8);
    return atexit(sub_0000000141526BE0);
}
