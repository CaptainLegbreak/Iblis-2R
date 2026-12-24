extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141D23630; // 0x0000000141D23630
void sub_0000000141522330(); // 0x0000000141522330

// 0x000000014002FDD0
int sub_000000014002FDD0()
{
    InitializeSRWLock(&g_0000000141D23630);
    return atexit(sub_0000000141522330);
}
