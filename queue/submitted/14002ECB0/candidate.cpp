extern "C" int __cdecl atexit(void (__cdecl* pfn)(void));

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(_RTL_SRWLOCK* pLock);

extern _RTL_SRWLOCK g_0000000141E11CC0; // 0x0000000141E11CC0
void sub_00000001415AEBA0(); // 0x00000001415AEBA0

// 0x000000014002ECB0
int sub_000000014002ECB0()
{
    InitializeSRWLock(&g_0000000141E11CC0);
    return atexit(sub_00000001415AEBA0);
}
